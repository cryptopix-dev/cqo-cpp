#ifndef CQO_HPP
#define CQO_HPP

#include <cmath>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

namespace cqo {

namespace axis {
const std::string COHERENCE = "Cr0";
const std::string ENTANGLEMENT = "Cr1";
const std::string DECOHERENCE = "Cr2";
} // namespace axis

class ChromaticState {
public:
  std::vector<double> vector;

  ChromaticState(double alpha = 1.0, double beta = 0.0, double gamma = 0.0) {
    vector = {alpha, beta, gamma};
    normalize();
  }

  double get_c0() const { return vector[0]; }
  double get_c1() const { return vector[1]; }
  double get_c2() const { return vector[2]; }

  void normalize() {
    double mag = std::sqrt(std::pow(vector[0], 2) + std::pow(vector[1], 2) +
                           std::pow(vector[2], 2));
    if (mag == 0) {
      vector = {1.0, 0.0, 0.0};
    } else {
      vector[0] /= mag;
      vector[1] /= mag;
      vector[2] /= mag;
    }
  }

  void evolve(double delta) {
    double theta = delta * 0.5;
    double c0 = vector[0];
    double c1 = vector[1];

    double next_c0 = c0 * std::cos(theta) - c1 * std::sin(theta);
    double next_c1 = c0 * std::sin(theta) + c1 * std::cos(theta);

    vector[0] = next_c0;
    vector[1] = next_c1;
    normalize();
  }

  double interact(double shear_intensity = 0.1) {
    double phi = shear_intensity;
    double c0 = vector[0];
    double c2 = vector[2];

    double next_c0 = c0 * std::cos(phi) - c2 * std::sin(phi);
    double next_c2 = c0 * std::sin(phi) + c2 * std::cos(phi);

    vector[0] = next_c0;
    vector[2] = next_c2;
    normalize();

    return calculate_shear();
  }

  double calculate_shear() const { return std::abs(vector[2]); }

  std::string measure() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    double r = dis(gen);
    double p0 = vector[0] * vector[0];
    double p1 = vector[1] * vector[1];

    std::string outcome;
    if (r < p0) {
      outcome = axis::COHERENCE;
      vector = {1.0, 0.0, 0.0};
    } else if (r < p0 + p1) {
      outcome = axis::ENTANGLEMENT;
      vector = {0.0, 1.0, 0.0};
    } else {
      outcome = axis::DECOHERENCE;
      vector = {0.0, 0.0, 1.0};
    }
    return outcome;
  }
};

class QuantumSystem {
public:
  std::string id;
  ChromaticState chi;
  QuantumSystem *entangled_partner;

  QuantumSystem(std::string id)
      : id(id), chi(1, 0, 0), entangled_partner(nullptr) {}

  void entangle(QuantumSystem *other_system) {
    this->entangled_partner = other_system;
    other_system->entangled_partner = this;

    double bell_val = 0.70710678;
    this->chi.vector = {bell_val, bell_val, 0.0};
    other_system->chi.vector = {bell_val, bell_val, 0.0};

    this->chi.normalize();
    other_system->chi.normalize();
  }

  double check_correlation() {
    if (!this->entangled_partner)
      return 0.0;

    double dot = (this->chi.vector[0] * this->entangled_partner->chi.vector[0] +
                  this->chi.vector[1] * this->entangled_partner->chi.vector[1] +
                  this->chi.vector[2] * this->entangled_partner->chi.vector[2]);
    return std::abs(dot);
  }
};

// --- PROTOCOL LAYER ---

class FileSealer {
public:
  static ChromaticState seal(std::string file_hash) {
    // 1. Seed Generation (Parse Hex)
    unsigned int segment_a = std::stoul(file_hash.substr(0, 8), nullptr, 16);
    unsigned int segment_b = std::stoul(file_hash.substr(8, 8), nullptr, 16);

    // 2. Map to Spherical
    double max_int = 4294967295.0; // 0xFFFFFFFF
    double theta = (segment_a / max_int) * 3.14159265359;
    double phi = (segment_b / max_int) * (2 * 3.14159265359);

    // 3. Spherical to Cartesian
    double alpha = std::sin(theta) * std::cos(phi);
    double beta = std::sin(theta) * std::sin(phi);
    double gamma = std::cos(theta);

    // 4. Enforce Coherence
    alpha = std::abs(alpha) + 0.5;

    return ChromaticState(alpha, beta, gamma);
  }

  static bool verify(ChromaticState vector_state, std::string original_hash) {
    ChromaticState expected = seal(original_hash);
    double dot = (vector_state.get_c0() * expected.get_c0() +
                  vector_state.get_c1() * expected.get_c1() +
                  vector_state.get_c2() * expected.get_c2());
    return dot > 0.999;
  }
};

class QKDSession {
public:
  QuantumSystem *alice;
  QuantumSystem *bob;
  std::vector<int> key_buffer;
  bool is_secure;

  QKDSession(QuantumSystem *a, QuantumSystem *b)
      : alice(a), bob(b), is_secure(true) {}

  bool negotiate_key(int bit_length, std::string &out_key) {
    key_buffer.clear();
    int attempts = 0;
    int max_attempts = bit_length * 10;

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    while (key_buffer.size() < bit_length && attempts < max_attempts) {
      attempts++;

      // 1. Preparation
      int bit = (dis(gen) > 0.5) ? 1 : 0;
      bool rect = (dis(gen) > 0.5);

      alice->chi.normalize();
      if (rect) {
        alice->chi.vector = (bit == 0) ? std::vector<double>{1, 0, 0}
                                       : std::vector<double>{0, 1, 0};
      } else {
        double bell = 0.70710678;
        alice->chi.vector = (bit == 0) ? std::vector<double>{bell, bell, 0}
                                       : std::vector<double>{bell, -bell, 0};
      }

      // 2. Transmission (Noise Check)
      if (alice->chi.calculate_shear() > 0.1) {
        is_secure = false;
        continue;
      }

      // 3. Measurement
      bool bob_rect = (dis(gen) > 0.5);
      if (rect == bob_rect) {
        key_buffer.push_back(bit);
      }
    }

    if (key_buffer.size() == bit_length) {
      out_key = "";
      for (int b : key_buffer)
        out_key += std::to_string(b);
      return true;
    }
    return false;
  }
};

class NoiseEngine {
  double x;

public:
  NoiseEngine(double seed = 0.5) : x(seed) {}

  double drift() {
    double r = 3.99;
    x = r * x * (1 - x);
    return x * 0.1;
  }
};
} // namespace cqo

#endif // CQO_HPP
