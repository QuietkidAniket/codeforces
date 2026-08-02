import java.util.*;

class Edge implements Comparable<Edge>{

    int u, v, w;

    Edge(int u, int v, int w) {
        this.u = u;
        this.v = v;
        this.w = w;
    }

    @Override
    public int compareTo(Edge other){
        return Integer.compare(this.w, other.w);
    }
}

class bellmanford {

    private static final Integer INF = 10000000;

    public static void Main(String args[]) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        ArrayList<Edge> edges = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            int u = sc.nextInt(),
                v = sc.nextInt(),
                w = sc.nextInt();
            Edge edge = new Edge(u, v, w);
            edges.add(edge);
        }

        ArrayList<Integer> dist = new ArrayList<>(n + 1);
        for (int i = 0; i <= n; i++) dist.set(i, INF);
        for (int i = 0; i < n - 1; i++) {
            for (Edge e : edges) {
                if (
                    dist.get(e.u) != INF && dist.get(e.u) + e.w < dist.get(e.v)
                ) {
                    dist.set(e.v, dist.get(e.u) + e.w);
                }
            }
        }

        boolean hasnegcycle = false;
        for (Edge e : edges) {
            if (dist.get(e.u) != INF && dist.get(e.u) + e.w < dist.get(e.v)) {
                hasnegcycle = true;
                break;
            }
        }
    }
}
