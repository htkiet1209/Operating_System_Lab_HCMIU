from mrjob.job import MRJob
import math

class MRFactorial(MRJob):

    def mapper(self, _, line):
        line = line.strip()
        if not line:
            return

        n = int(line)

        # Compute factorial using Python arbitrary-precision arithmetic
        result = math.factorial(n)

        yield n, result


if __name__ == '__main__':
    MRFactorial.run()
