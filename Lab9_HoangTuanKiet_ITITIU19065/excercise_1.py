from mrjob.job import MRJob

class MRReverseLinkedList(MRJob):

    def mapper(self, _, line):
        # Remove leading/trailing spaces
        line = line.strip()

        # Skip empty lines
        if not line:
            return

        # Split the linked list elements
        elements = line.split()

        # Reverse the list
        reversed_list = elements[::-1]

        # Output as space-separated string
        yield None, " ".join(reversed_list)


if __name__ == '__main__':
    MRReverseLinkedList.run()
