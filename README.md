# Eternity-Homomorphic-DB 🔒🧮

![Architecture](https://img.shields.io/badge/Architecture-Database%20Engine-blue)
![Language](https://img.shields.io/badge/Core-C%2B%2B%2020-orange)
![License](https://img.shields.io/badge/License-MIT-green)

A Database Engine built on **Fully Homomorphic Encryption (FHE)**.

In standard databases, data is encrypted "at rest" (on the disk) and "in transit" (over HTTPS). However, when the database needs to run a query (like `SELECT SUM(balance)`), it must *decrypt* the data into RAM, leaving it vulnerable to memory dumps and insider threats.

Eternity DB solves this. It performs mathematical operations **directly on the encrypted ciphertext** without ever needing the decryption key.

## 🚀 FHE Architecture

```mermaid
graph TD
    subgraph Client Application
        PK[Public Key]
        SK[Secret Key]
        Data[Raw Data]
        Data -->|Encrypt via PK| Cipher
    end
    
    subgraph Cloud Database Server
        Query[SQL Query: SUM]
        FHEAdd[Polynomial Ring Addition]
    end
    
    Cipher -->|Over HTTPS| FHEAdd
    Query --> FHEAdd
    FHEAdd -->|Encrypted Result| Decrypt
    
    subgraph Client Application
        Decrypt[Decrypt via SK]
        Result[Plaintext Result]
    end
    
    Decrypt --> Result
```

### Core Components
1. **Ring-LWE Engine (`src/fhe/ring_lwe.hpp`):** Represents data as polynomials in a ring modulo `q`. By adding the polynomials of two ciphertexts, the underlying plaintexts are added mathematically. 

## 🛠️ Build & Run

```bash
mkdir build && cd build
cmake ..
make
./eternity
```

## 👨‍💻 Author
**Abdulkadir Turan** - Applied Cryptography Engineer

## 📜 License
MIT License.
