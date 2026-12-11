#include <stdio.h>

#define MAX 10
#define INF 999

int D, N;
char dest[MAX][10], nbr[MAX][10];
int link[MAX], adv[MAX][MAX];

void print_table() {
    printf("\nDest\t");
    for (int i = 0; i < N; i++) printf("Via %s\t", nbr[i]);
    printf("Best Cost\tNext Hop\n");

    for (int j = 0; j < D; j++) {
        int best = INF, hop = -1;
        printf("%s\t", dest[j]);

        for (int i = 0; i < N; i++) {
            int cost = (adv[i][j] >= INF) ? INF : link[i] + adv[i][j];
            if (cost >= INF) printf("INF\t");
            else printf("%d\t", cost);

            if (cost < best) {
                best = cost;
                hop = i;
            }
        }

        if (hop == -1) printf("INF\t\t-\n");
        else printf("%d\t\t%s\n", best, nbr[hop]);
    }
}

int main() {
    printf("Enter number of destinations: ");
    scanf("%d", &D);

    printf("Enter destination names: ");
    for (int j = 0; j < D; j++) scanf("%s", dest[j]);

    printf("Enter number of neighbors: ");
    scanf("%d", &N);

    for (int i = 0; i < N; i++) {
        printf("Neighbor %d name and link cost: ", i);
        scanf("%s %d", nbr[i], &link[i]);
    }

    printf("\nEnter advertised distances (use 999 for INF):\n");
    for (int i = 0; i < N; i++) {
        printf("From %s to all destinations: ", nbr[i]);
        for (int j = 0; j < D; j++) scanf("%d", &adv[i][j]);
    }

    printf("\n--- Initial Routing Table ---");
    print_table();

    int u_nbr, u_dest, new_dist;
    while (1) {
        printf("\nUpdate advertised distance [neighbor_idx dest_idx new_dist] (-1 to exit): ");
        scanf("%d", &u_nbr);
        if (u_nbr < 0 || u_nbr >= N) break;
        scanf("%d %d", &u_dest, &new_dist);
        if (u_dest < 0 || u_dest >= D) break;

        adv[u_nbr][u_dest] = new_dist;
        printf("\n--- Updated Routing Table ---");
        print_table();
    }

    return 0;
}
