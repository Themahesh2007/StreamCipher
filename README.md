# Stream Cipher in C++
A C++ implementation of a **Modulo 26 Stream Cipher** that encrypts and decrypts alphabetic text using randomly generated keystreams. This project demonstrates the working of stream cipher encryption, modular arithmetic, and different Random Number Generator (RNG) techniques.

## Overview
A Stream Cipher encrypts plaintext character by character using a generated keystream.
This implementation uses modulo 26 arithmetic to encrypt and decrypt uppercase and lowercase English letters while preserving spaces, numbers, and special characters.

The encryption and decryption operations are:

**Encryption:**
C_i = (P_i + K_i) \mod 26

**Decryption:**
P_i = (C_i - K_i + 26) \mod 26

Where:
- `Pᵢ` = Plaintext character value
- `Cᵢ` = Ciphertext character value
- `Kᵢ` = Keystream value (0–25)

## Features
- Implements a Modulo 26 Stream Cipher.
- Supports both encryption and decryption.
- Supports uppercase and lowercase English alphabets.
- Preserves spaces, digits, and special characters.
- Generates a keystream based on the selected RNG.
- Displays the generated keystream and encryption details.
- Uses an abstract base class and inheritance.
- Supports seeded random number generation for reproducible results.

## Random Number Generators (RNG)
The program provides three RNG options:

### 1. TRNG (True Random Number Generator)
- Uses C++ `random_device`.
- Generates random keystream values between 0 and 25.
- Does not require a seed key.
- The generated keystream must be retained for decryption.

### 2. PRNG (Pseudo Random Number Generator)
- Uses the C++ `mt19937` random number engine.
- Requires a seed key.
- Generates a deterministic keystream.
- The same seed and input length reproduce the same keystream.

### 3. Demonstration PRNG (NOT CSPRNG)
- Uses `mt19937_64` with a `seed_seq`.
- Requires a seed key.
- Demonstrates another pseudo-random number generation approach.
- Produces a repeatable keystream for the same seed.

**Note:** 
Neither `mt19937` nor `mt19937_64` is cryptographically secure. 
## Technologies Used

- **Programming Language:**
-  C++
-  
- **Header Files:**
  - `iostream`
  - `string`
  - `random`
  - `vector`
  - `limits`

## Object-Oriented Programming Concepts
The project demonstrates the following OOP concepts:

- **Abstraction:**
- Abstract base class `Cipher` defines the encryption and decryption interfaces.

- **Inheritance:**
-  `StreamCipherMod26` inherits from the `Cipher` class.
-  
- **Polymorphism:**
-  Virtual functions `encrypt()` and `decrypt()` are overridden in the derived class.
-  
- **Encapsulation:**
- Data members and keystream generation logic are organized within classes.

## How to Run

### 1. Clone the Repository
```bash
git clone <repository-url>
```

### 2. Navigate to the Project Directory
```bash
cd <project-folder>
```

### 3. Compile the Program
```bash
g++ main.cpp -o stream_cipher
```

### 4. Execute the Program

**Windows:**
```bash
stream_cipher.exe
```

**Linux:**
```bash
./stream_cipher
```

## Program Menu
When the program runs, the following menu appears:

```text
================================
===== Stream Cipher Menu ======
================================

1. Encryption
2. Decryption
3. Exit
```

The user can select encryption or decryption and then choose one of the three available RNG techniques.

## Working
1. Select Encryption or Decryption.
2. Choose the required Random Number Generator.
3. Enter the plaintext or ciphertext.
4. Enter the seed key if PRNG or Demonstration PRNG is selected.
5. The program generates or reproduces the keystream.
6. The encryption or decryption operation is performed using modulo 26 arithmetic.
7. The final result and generated keystream are displayed.

**Important:** 
For TRNG decryption, the original keystream must be available from the encryption operation. The current implementation retains it only during the same program execution and object lifetime.

## Limitations
- Supports only English alphabetic characters for encryption.
- Non-alphabetic characters remain unchanged.
- The keystream is generated according to the input string length.
- TRNG keystreams are not reproducible using a seed.
- The current implementation is educational and is not suitable for protecting sensitive information.
- The PRNG implementations are not cryptographically secure.

## Learning Outcomes
Through this project, we understand:

- Working principles of stream ciphers.
- Modulo 26 encryption and decryption.
- Difference between TRNG and PRNG.
- Seed-based pseudo-random number generation.
- C++ random number generation libraries.
- Object-oriented programming concepts in cryptography.

## Author
**Mahesh Yeotikar**
- GitHub: [Themahesh2007](https://github.com/Themahesh2007)
