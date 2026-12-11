#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in srv = {0}, cli = {0};
    socklen_t len = sizeof(cli);

    srv.sin_family = AF_INET;
    srv.sin_port = htons(8080);
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sock, (struct sockaddr *)&srv, sizeof(srv)) < 0) {
        perror("bind");
        return 1;
    }

    int drop;
    printf("How many ACKs to drop (0 = prompt ACK): ");
    scanf("%d", &drop);
    printf("Receiver listening on 127.0.0.1:8080...\n");

    char buf[120], msg[100], ack[50];
    while (1) {
        memset(buf, 0, sizeof(buf));
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&cli, &len);
        if (n <= 0) continue;

        int seq;
        if (sscanf(buf, "%d|%[^\n]", &seq, msg) == 2) {
            printf("\nReceived -> Seq=%d, Msg=\"%s\"\n", seq, msg);

            if (drop > 0) {
                drop--;
                printf("Simulating missed ACK (remaining drops: %d)\n", drop);
                continue;
            }

            snprintf(ack, sizeof(ack), "ACK|%d", seq);
            sendto(sock, ack, strlen(ack), 0, (struct sockaddr *)&cli, len);
            printf("Sent -> %s\n", ack);
        }
    }

    close(sock);
    return 0;
}
