from mrjob.job import MRJob
from mrjob.step import MRStep

INF = 10**9

class MRDijkstra(MRJob):

    def configure_args(self):
        super().configure_args()
        self.add_passthru_arg('--source', type=int, default=1)

    def steps(self):
        return [
            MRStep(mapper=self.mapper_init,
                   reducer=self.reducer_init),
            MRStep(mapper=self.mapper_dijkstra,
                   reducer=self.reducer_dijkstra)
        ]

    # ---------- STEP 1: Build graph ----------
    def mapper_init(self, _, line):
        src, dst, weight = map(int, line.split())
        yield src, ('EDGE', dst, weight)
        yield dst, ('NODE',)

    def reducer_init(self, node, values):
        adj = []
        for v in values:
            if v[0] == 'EDGE':
                adj.append((v[1], v[2]))

        dist = 0 if node == self.options.source else INF
        yield node, (dist, adj)

    # ---------- STEP 2: Dijkstra iteration ----------
    def mapper_dijkstra(self, node, value):
        dist, adj = value

        # Emit node structure
        yield node, ('NODE', dist, adj)

        # Emit distance proposals
        if dist < INF:
            for neighbor, weight in adj:
                yield neighbor, ('DIST', dist + weight)

    def reducer_dijkstra(self, node, values):
        min_dist = INF
        adj = []

        for v in values:
            if v[0] == 'NODE':
                min_dist = min(min_dist, v[1])
                adj = v[2]
            elif v[0] == 'DIST':
                min_dist = min(min_dist, v[1])

        yield node, (min_dist, adj)


if __name__ == '__main__':
    MRDijkstra.run()
