#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return 1; }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in srv = {0}, cli = {0};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(9090);
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sock, (struct sockaddr *)&srv, sizeof(srv)) < 0) {
        perror("bind");
        close(sock);
        return 1;
    }

    int drop = 0;
    printf("Drop how many ACKs? (0 = prompt ACK, 1 = drop 1st ACK): ");
    scanf("%d", &drop);

    printf("Receiver listening on 127.0.0.1:9090...\n");
    fflush(stdout);

    char buf[128], ack[64];
    while (1) {
        socklen_t len = sizeof(cli);
        memset(buf, 0, sizeof(buf));
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&cli, &len);
        if (n <= 0) continue;
        buf[n] = '\0';

        char *sep = strchr(buf, '|');
        if (!sep) continue;
        *sep = '\0';
        int seq = atoi(buf);
        char *msg = sep + 1;

        printf("\nReceived -> Seq=%d, Msg=\"%s\"\n", seq, msg);

        if (drop > 0) {
            drop--;
            printf("Missed ACK simulated (drops left: %d)\n", drop);
            continue;
        }

        snprintf(ack, sizeof(ack), "ACK|%d", seq);
        sendto(sock, ack, strlen(ack), 0, (struct sockaddr *)&cli, len);
        printf("Sent -> %s\n", ack);
    }

    close(sock);
    return 0;
}
