from mrjob.job import MRJob
import math

class MRPrimeSum(MRJob):
    def mapper(self, _, line):
        # Parse input range (e.g., "1 10000000")
        start, end = map(int, line.strip().split())
        # Divide the range into smaller chunks (e.g., 100,000 numbers per chunk)
        chunk_size = 100000
        for chunk_start in range(start, end + 1, chunk_size):
            chunk_end = min(chunk_start + chunk_size - 1, end)
            # Yield prime numbers in this chunk
            for num in range(chunk_start, chunk_end + 1):
                if self.is_prime(num):
                    yield None, num

    def reducer(self, _, numbers):
        # Sum all prime numbers
        total = sum(numbers)
        yield "Sum of primes", total

    def is_prime(self, n):
        # Handle edge cases
        if n < 2:
            return False
        if n == 2:
            return True
        if n % 2 == 0:
            return False
        # Check odd divisors up to sqrt(n)
        for i in range(3, int(math.sqrt(n)) + 1, 2):
            if n % i == 0:
                return False
        return True

if __name__ == '__main__':
    MRPrimeSum.run()