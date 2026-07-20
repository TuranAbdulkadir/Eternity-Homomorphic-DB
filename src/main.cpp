#include <iostream>
#include <vector>
#include "fhe/ring_lwe.hpp"

using namespace eternity;

int main() {
    std::cout << "====================================================\n";
    std::cout << "  ETERNITY HOMOMORPHIC DATABASE (C++)\n";
    std::cout << "  Zero-Trust Fully Encrypted Query Engine\n";
    std::cout << "====================================================\n\n";

    FHEEngine engine;

    // 1. Client Encrypts Data (Client holds the Private Key)
    std::cout << "\n[Client] Encrypting Bank Balances (Alice: $500, Bob: $300)...\n";
    FHECiphertext enc_alice = engine.encrypt(500);
    FHECiphertext enc_bob = engine.encrypt(300);

    // 2. Data is sent to the Cloud Database (Cloud DOES NOT have the Private Key)
    std::cout << "\n[Cloud DB] Received encrypted payloads.\n";
    std::cout << "[Cloud DB] Executing Query: SELECT SUM(balance) FROM Accounts;\n";
    
    // 3. Cloud Database performs Homomorphic Addition
    FHECiphertext enc_total = engine.add_encrypted(enc_alice, enc_bob);
    std::cout << "[Cloud DB] Query executed. Sending ENCRYPTED result back to client.\n";

    // 4. Client Decrypts the result
    std::cout << "\n[Client] Received encrypted result from Cloud.\n";
    int32_t decrypted_total = engine.decrypt(enc_total);

    std::cout << "[Client] Decrypted Total: $" << decrypted_total << "\n";
    if (decrypted_total == 800) {
        std::cout << "\n[Success] Homomorphic properties perfectly preserved computational integrity!\n";
    }

    return 0;
}
