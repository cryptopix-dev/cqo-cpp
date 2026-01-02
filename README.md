# Color-Based Quantum Ontology (CQO) - C++ Library

> **High-Performance Embedded Quantum Simulation & Security.**

**`cqo-cpp`** is a header-only C++ library for running CQO logic on embedded systems (Arduino, ESP32) and high-performance servers.

---

## 📦 Integration

Since this is a **Header-Only Library**, simply copy `include/cqo.hpp` into your project.

```cpp
#include "cqo.hpp"
```

## 🚀 Core Features

*   **⚡ Zero-Overhead:** Pure C++11 templated logic.
*   **🛡️ File Sealing:** `FileSealer::seal(hash)` for integrity checks.
*   **🔑 QKD:** `QKDSession` class for key exchange simulation.
*   **🌊 Noise:** `NoiseEngine` for chaotic drift.

## 📚 Usage Examples

### 1. Basic State Simulation
```cpp
#include <iostream>
#include "cqo.hpp"

int main() {
    cqo::ChromaticState state(1.0, 0.0, 0.0);
    state.evolve(0.5);
    std::cout << "Vector: " << state.get_c0() << std::endl;
    return 0;
}
```

### 2. Digital Sealing
```cpp
std::string hash = "a3f5c2d1..."; 
cqo::ChromaticState signature = cqo::FileSealer::seal(hash);

if (cqo::FileSealer::verify(signature, hash)) {
    std::cout << "Integrity Verified." << std::endl;
}
```

---

## 👤 Author & Support

**Created by Siddhu Chelluru**  
*Founder, CRYPTOPIX PRIVATE LIMITED*

*   **Email:** [founder@cryptopix.in](mailto:founder@cryptopix.in)
*   **Support:** [support@cryptopix.in](mailto:support@cryptopix.in)
*   **Website:** [https://cryptopix.in](https://cryptopix.in)

© 2026 CRYPTOPIX PRIVATE LIMITED. All Rights Reserved.
