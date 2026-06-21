from mrjob.job import MRJob
from mrjob.step import MRStep
import random
import os
import math

class MRRSAKeyGen(MRJob):
    def steps(self):
        return [
            MRStep(mapper_init=self.mapper_init_prime,
                   mapper=self.mapper_find_primes,
                   reducer=self.reducer_select_pair),
            MRStep(mapper=self.mapper_compute_rsa,
                   reducer=self.reducer_output_rsa)
        ]
    # ---------- Mapper init ----------
    def mapper_init_prime(self):
        # Seed random number generator with process ID for uniqueness
        random.seed(os.getpid())
        self.bit_length = 128  # 128-bit primes for local machine
        self.k = 10  # Miller-Rabin iterations
    # ---------- Job 1: Find prime pairs ----------
    def mapper_find_primes(self, _, line):
        # Read number of candidates to generate
        num_candidates = int(line.strip())
        primes = []
        # Generate candidates and test for primality
        for _ in range(num_candidates):
            # Generate random 128-bit odd number
            candidate = random.getrandbits(self.bit_length) | 1
            if self.miller_rabin(candidate, self.k):
                primes.append(candidate)
        # Yield pairs of distinct primes
        for i in range(len(primes)):
            for j in range(i + 1, len(primes)):
                yield None, (primes[i], primes[j])

    def reducer_select_pair(self, _, pairs):
        # Select the first valid prime pair
            # Ensure distinct primes
        for p, q in pairs:
            if p != q:
                yield None, (p, q)
                break  # take first valid pair only
    # ---------- Job 2: Compute RSA ----------
    def mapper_compute_rsa(self, _, pair):
        # Compute RSA key components
        p, q = pair
        n = p * q
        phi = (p - 1) * (q - 1)
        e = 65537  # Standard public exponent
        # Compute private exponent d = e^(-1) mod phi
        d = self.mod_inverse(e, phi)
        if d:  # Ensure modular inverse exists
            yield None, (n, e, d)

    def reducer_output_rsa(self, _, rsa_components):
        # Output the first RSA key set
        for n, e, d in rsa_components:
            yield "n", n
            yield "e", e
            yield "d", d
            break
    # ---------- Miller–Rabin ----------
    def miller_rabin(self, n, k):
        if n <= 1:
            return False
        if n <= 3:
            return True
        if n % 2 == 0:
            return False

        r, d = 0, n - 1
        while d % 2 == 0:
            r += 1
            d //= 2

        for _ in range(k):
            a = random.randrange(2, n - 2)
            x = pow(a, d, n)
            if x == 1 or x == n - 1:
                continue
            for _ in range(r - 1):
                x = pow(x, 2, n)
                if x == n - 1:
                    break
            else:
                return False
        return True
    # ---------- Modular inverse ----------
    def mod_inverse(self, a, m):
        # Compute modular inverse using extended GCD
        def extended_gcd(a, b):
            if b == 0:
                return a, 1, 0
            g, x1, y1 = extended_gcd(b, a % b)
            x = y1
            y = x1 - (a // b) * y1
            return g, x, y

        g, x, _ = extended_gcd(a, m)
        if g != 1:
            return None
        return x % m
    
if __name__ == '__main__':
    MRRSAKeyGen.run()