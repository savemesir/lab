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
    int seq, timeout_sec, max_attempts;

    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';

    printf("Enter sequence number (0 or 1): ");
    scanf("%d", &seq);

    printf("Enter timeout in seconds (e.g., 2): ");
    scanf("%d", &timeout_sec);
    if (timeout_sec <= 0) timeout_sec = 1;

    printf("Enter max attempts (e.g., 3): ");
    scanf("%d", &max_attempts);
    if (max_attempts <= 0) max_attempts = 1;

    // ================= EXAM SENDER LOGIC START =================
    struct timeval tv = {timeout_sec, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    snprintf(pkt, sizeof(pkt), "%d|%s", seq, msg);
    int delivered = 0;

    for (int attempt = 1; attempt <= max_attempts; attempt++) {
        printf("\n[Attempt %d] Sending -> Seq=%d, Msg=\"%s\"\n", attempt, seq, msg);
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
                printf("Valid ACK received (%s). Transmission complete.\n", ack);
                delivered = 1;
                break;
            } else {
                printf("Wrong ACK (%s). Retransmitting...\n", ack);
            }
        }
    }

    if (!delivered)
        printf("\nFailed: No valid ACK after %d attempts.\n", max_attempts);
    // ================== EXAM SENDER LOGIC END ==================

    close(sock);
    return 0;
}
