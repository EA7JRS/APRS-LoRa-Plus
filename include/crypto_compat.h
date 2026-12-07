/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (tracker).
 * Licensed under the GNU General Public License, version 3 or later.
 *
 * SHA-256 y verificacion ECDSA P-256 con la interfaz que tenga la plataforma. ESP-IDF 6 (mbedTLS 4) ya no trae las
 * funciones directas de mbedTLS (mbedtls/sha256.h, ecdsa.h...): solo queda PSA Crypto. Las plataformas anteriores
 * siguen con las funciones directas. Con CRYPTO_COMPAT_FORCE_PSA se elige PSA a mano (pruebas en el PC).
 */
#ifndef CRYPTO_COMPAT_H_
#define CRYPTO_COMPAT_H_

#include <stddef.h>
#include <stdint.h>

#if defined(ESP_PLATFORM)
    #include <esp_idf_version.h>
#endif
#if defined(CRYPTO_COMPAT_FORCE_PSA) || (defined(ESP_IDF_VERSION_MAJOR) && ESP_IDF_VERSION_MAJOR >= 6)
    #define CRYPTO_COMPAT_PSA 1
#else
    #define CRYPTO_COMPAT_PSA 0
#endif

#if CRYPTO_COMPAT_PSA
#include <psa/crypto.h>

namespace CryptoCompat {

    struct Sha256 { psa_hash_operation_t op; bool open; };

    inline bool sha256Begin(Sha256& c) {
        c.op   = psa_hash_operation_init();
        c.open = psa_crypto_init() == PSA_SUCCESS && psa_hash_setup(&c.op, PSA_ALG_SHA_256) == PSA_SUCCESS;
        return c.open;
    }
    inline bool sha256Update(Sha256& c, const uint8_t* data, size_t len) {
        return c.open && psa_hash_update(&c.op, data, len) == PSA_SUCCESS;
    }
    inline bool sha256Finish(Sha256& c, uint8_t digest[32]) {
        if (!c.open) return false;
        size_t n = 0;
        c.open = false;
        return psa_hash_finish(&c.op, digest, 32, &n) == PSA_SUCCESS && n == 32;
    }
    inline void sha256Abort(Sha256& c) {
        if (c.open) psa_hash_abort(&c.op);
        c.open = false;
    }
    inline bool sha256(const uint8_t* data, size_t len, uint8_t digest[32]) {
        size_t n = 0;
        return psa_crypto_init() == PSA_SUCCESS && psa_hash_compute(PSA_ALG_SHA_256, data, len, digest, 32, &n) == PSA_SUCCESS && n == 32;
    }

    // Clave publica sin comprimir (0x04 + X + Y, 65 bytes), huella SHA-256 y firma r || s (64 bytes)
    inline bool ecdsaP256Verify(const uint8_t pub[65], const uint8_t hash[32], const uint8_t sig[64]) {
        if (psa_crypto_init() != PSA_SUCCESS) return false;
        psa_key_attributes_t attr = psa_key_attributes_init();
        psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_PUBLIC_KEY(PSA_ECC_FAMILY_SECP_R1));
        psa_set_key_bits(&attr, 256);
        psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_VERIFY_HASH);
        psa_set_key_algorithm(&attr, PSA_ALG_ECDSA(PSA_ALG_SHA_256));
        psa_key_id_t key = 0;
        if (psa_import_key(&attr, pub, 65, &key) != PSA_SUCCESS) return false;
        const bool good = psa_verify_hash(key, PSA_ALG_ECDSA(PSA_ALG_SHA_256), hash, 32, sig, 64) == PSA_SUCCESS;
        psa_destroy_key(key);
        return good;
    }

}

#else
#include <mbedtls/sha256.h>
#include <mbedtls/ecdsa.h>
#include <mbedtls/ecp.h>
#include <mbedtls/bignum.h>

namespace CryptoCompat {

    struct Sha256 { mbedtls_sha256_context ctx; bool open; };

    inline bool sha256Begin(Sha256& c) {
        mbedtls_sha256_init(&c.ctx);
        mbedtls_sha256_starts(&c.ctx, 0);
        c.open = true;
        return true;
    }
    inline bool sha256Update(Sha256& c, const uint8_t* data, size_t len) {
        if (!c.open) return false;
        mbedtls_sha256_update(&c.ctx, data, len);
        return true;
    }
    inline bool sha256Finish(Sha256& c, uint8_t digest[32]) {
        if (!c.open) return false;
        mbedtls_sha256_finish(&c.ctx, digest);
        mbedtls_sha256_free(&c.ctx);
        c.open = false;
        return true;
    }
    inline void sha256Abort(Sha256& c) {
        if (c.open) mbedtls_sha256_free(&c.ctx);
        c.open = false;
    }
    inline bool sha256(const uint8_t* data, size_t len, uint8_t digest[32]) {
        mbedtls_sha256(data, len, digest, 0);
        return true;
    }

    inline bool ecdsaP256Verify(const uint8_t pub[65], const uint8_t hash[32], const uint8_t sig[64]) {
        mbedtls_ecp_group grp; mbedtls_ecp_point q; mbedtls_mpi r, s;
        mbedtls_ecp_group_init(&grp); mbedtls_ecp_point_init(&q); mbedtls_mpi_init(&r); mbedtls_mpi_init(&s);
        const bool good = mbedtls_ecp_group_load(&grp, MBEDTLS_ECP_DP_SECP256R1) == 0 &&
                          mbedtls_ecp_point_read_binary(&grp, &q, pub, 65) == 0 &&
                          mbedtls_mpi_read_binary(&r, sig, 32) == 0 && mbedtls_mpi_read_binary(&s, sig + 32, 32) == 0 &&
                          mbedtls_ecdsa_verify(&grp, hash, 32, &q, &r, &s) == 0;
        mbedtls_mpi_free(&r); mbedtls_mpi_free(&s); mbedtls_ecp_point_free(&q); mbedtls_ecp_group_free(&grp);
        return good;
    }

}
#endif

#endif
