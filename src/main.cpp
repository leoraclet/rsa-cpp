#include <gmp.h>
#include <iostream>

#define PRIME_SIZE 1024              // Size of starting prime numbers in bits
#define BUFFER_SIZE (PRIME_SIZE / 8) // Size of buffer in bytes

// Public Key
typedef struct {
  mpz_t n; // Modulus
  mpz_t e; // Public Exponent
} Vk;

// Private key
typedef struct {
  mpz_t n;  // Modulus
  mpz_t e;  // Exponent
  mpz_t d;  // Private Exponent
  mpz_t p;  // Starting prime P
  mpz_t q;  // Starting prime Q
  mpz_t dp; // Inverse of d % (p - 1)
  mpz_t dq; // Inverse of d % (q - 1)
  mpz_t qi; // Inverse of q % (p)
} Pk;

/*
 * Generate a large prime number
 *
 * @param p: Prime number
 *
 * @return: None
 */

void gen_prime(mpz_t p) {
  char buff[BUFFER_SIZE];

  for (char &b : buff) {
    b = rand() % 0xFF;
  }

  buff[0] |= 0xC0;
  buff[BUFFER_SIZE - 1] |= 0x01;

  mpz_import(p, BUFFER_SIZE, 1, sizeof(buff[0]), 0, 0, buff);
  mpz_nextprime(p, p);
}

/*
 * Generate an RSA private / public key pair
 *
 * @param pk: Private Key
 * @param vk: Public Key
 *
 * @return None
 */

void gen_keys(Pk *pk, Vk *vk) {
  mpz_t tmp1, tmp2, phi;
  mpz_inits(tmp1, tmp2, phi, NULL);

  mpz_set_ui(pk->e, 65537); // Set E to 65537 for faster computation

  gen_prime(pk->p); // Generate prime P
  gen_prime(pk->q); // Generate prime Q

  mpz_mul(pk->n, pk->q, pk->p); // Compute N = P * Q

  mpz_sub_ui(tmp1, pk->p, 1); // P - 1
  mpz_sub_ui(tmp2, pk->q, 1); // Q - 1
  mpz_mul(phi, tmp1, tmp2);   // Phi = (P - 1) * (Q - 1)

  mpz_invert(pk->d, pk->e, phi); // Inverse of E % (Phi)

  mpz_mod(pk->dp, pk->d, tmp1);     // Inverse of D % (P - 1)
  mpz_mod(pk->dq, pk->d, tmp2);     // Inverse of D % (Q - 1)
  mpz_invert(pk->qi, pk->q, pk->p); // Inverse of Q % (P)

  mpz_set(vk->n, pk->n); // Set public key modulus
  mpz_set(vk->e, pk->e); // Set public key exponent
}

/*
 * Encrypt given string input to Hex
 *
 * @param plain: Plaintext input
 * @param vk: Public Key
 *
 * @return None
 */

std::string encrypt(const std::string &plain, Vk *vk) {
  mpz_t m, c;
  mpz_inits(m, c, NULL);

  // Import plaintext bytes into m
  mpz_import(m,
             plain.size(), // count
             1,            // order (most significant word first)
             1,            // size (1 byte per word)
             0,            // endian
             0,            // nails
             plain.data());

  // Ensure m < n
  if (mpz_cmp(m, vk->n) >= 0) {
    mpz_clears(m, c, NULL);
    throw std::runtime_error("Message too large for RSA modulus");
  }

  // c = m^e mod n
  mpz_powm(c, m, vk->e, vk->n);

  // Convert ciphertext to hex string
  char *hex = mpz_get_str(nullptr, 16, c);
  std::string result(hex);

  free(hex);
  mpz_clears(m, c, NULL);

  return result;
}

std::string decrypt(const std::string &cipher_hex, Pk *pk) {
  mpz_t c, m;
  mpz_inits(c, m, NULL);

  // Load ciphertext from hex
  mpz_set_str(c, cipher_hex.c_str(), 16);

  // m = c^d mod n
  mpz_powm(m, c, pk->d, pk->n);

  // Export decrypted bytes
  size_t count = 0;
  unsigned char *buf = (unsigned char *)mpz_export(nullptr, &count,
                                                   1, // order
                                                   1, // size
                                                   0, // endian
                                                   0, // nails
                                                   m);

  std::string result(reinterpret_cast<char *>(buf), count);

  free(buf);
  mpz_clears(c, m, NULL);

  return result;
}

int main() {
  srand(time(nullptr));

  Pk pk;
  Vk vk;

  // Initialize public key
  mpz_init(vk.n);
  mpz_init(vk.e);

  // Initialize private key
  mpz_init(pk.n);
  mpz_init(pk.e);
  mpz_init(pk.d);
  mpz_init(pk.p);
  mpz_init(pk.q);
  mpz_init(pk.dp);
  mpz_init(pk.dq);
  mpz_init(pk.qi);

  gen_keys(&pk, &vk);

  printf("P = %s\n", mpz_get_str(nullptr, 16, pk.p));
  printf("Q = %s\n", mpz_get_str(nullptr, 16, pk.q));
  printf("E = %s\n", mpz_get_str(nullptr, 16, pk.e));
  printf("N = %s\n", mpz_get_str(nullptr, 16, pk.n));
  printf("D = %s\n", mpz_get_str(nullptr, 16, pk.d));
  printf("DP = %s\n", mpz_get_str(nullptr, 16, pk.dp));
  printf("DQ = %s\n", mpz_get_str(nullptr, 16, pk.dq));
  printf("Q_INV = %s\n", mpz_get_str(nullptr, 16, pk.qi));

  printf("\n\n--------------------------\n\n");

  std::string msg = "Hello RSA!";
  std::string cipher = encrypt(msg, &vk);
  std::string plain = decrypt(cipher, &pk);

  std::cout << "Plain:  " << msg << std::endl;
  std::cout << "Cipher: " << cipher << std::endl;
  std::cout << "Decrypted: " << plain << std::endl;

  return 0;
}
