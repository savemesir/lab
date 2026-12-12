#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return 1; }

    struct sockaddr_in srv = {0};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(9090);
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");

    char msg[100], pkt[128], ack[64];
    int total_pkts, timeout_sec, max_attempts;

    printf("Enter number of packets: ");
    scanf("%d", &total_pkts);

    printf("Enter timeout in seconds (e.g., 2): ");
    scanf("%d", &timeout_sec);
    if (timeout_sec <= 0) timeout_sec = 1;

    printf("Enter max attempts per packet (e.g., 3): ");
    scanf("%d", &max_attempts);
    if (max_attempts <= 0) max_attempts = 1;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    struct timeval tv = {timeout_sec, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    for (int i = 0; i < total_pkts; i++) {
        int seq = i % 2;
        int delivered = 0;

        printf("\nEnter message for Packet %d (Seq=%d): ", i + 1, seq);
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\r\n")] = '\0';

        snprintf(pkt, sizeof(pkt), "%d|%s", seq, msg);

        for (int attempt = 1; attempt <= max_attempts; attempt++) {
            printf("[Packet %d | Attempt %d] Sending -> Seq=%d, Msg=\"%s\"\n", i + 1, attempt, seq, msg);
            sendto(sock, pkt, strlen(pkt), 0, (struct sockaddr *)&srv, sizeof(srv));

            memset(ack, 0, sizeof(ack));
            int n = recvfrom(sock, ack, sizeof(ack) - 1, 0, NULL, NULL);

            if (n < 0) {
                if (errno == EAGAIN || errno == EWOULDBLOCK)
                    printf("Timeout! No ACK within %ds. Retransmitting...\n", timeout_sec);
                else
                    perror("recvfrom");
            } else {
                ack[n] = '\0';
                int ack_seq;
                if (sscanf(ack, "ACK|%d", &ack_seq) == 1 && ack_seq == seq) {
                    printf("Valid ACK received (%s).\n", ack);
                    delivered = 1;
                    break;
                } else {
                    printf("Wrong ACK (%s). Retransmitting...\n", ack);
                }
            }
        }

        if (!delivered) {
            printf("\nFailed on Packet %d after %d attempts. Stopping.\n", i + 1, max_attempts);
            break;
        }
    }

    close(sock);
    return 0;
}
