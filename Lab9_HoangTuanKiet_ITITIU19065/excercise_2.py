from mrjob.job import MRJob

class MRDetectDuplicates(MRJob):

    def mapper(self, key, line):
        # key is the byte offset, not line number
        line = line.strip()
        if not line:
            return

        # Convert elements to a list
        elements = line.split()

        # Detect duplicates
        has_duplicates = len(elements) != len(set(elements))

        # Use 1-based array ID (line number)
        array_id = key + 1

        yield array_id, has_duplicates


if __name__ == '__main__':
    MRDetectDuplicates.run()
