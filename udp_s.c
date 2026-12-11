#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

int main() {
    // --- Basic Socket Setup (Provided in Exam) ---
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in srv = {0};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(8080);
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");

    char msg[100], pkt[120], ack[50];
    int seq, timeout_sec, max_attempts;

    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';

    printf("Enter sequence number (0 or 1): ");
    scanf("%d", &seq);

    printf("Enter timeout (sec) and max attempts: ");
    scanf("%d %d", &timeout_sec, &max_attempts);

    // ==================================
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
            int ack_seq;
            if (sscanf(ack, "ACK|%d", &ack_seq) == 1 && ack_seq == seq) {
                printf("Valid ACK received (%s). Transmission complete.\n", ack);
                delivered = 1;
                break;
            } else {
                printf("Invalid/wrong ACK (%s). Retransmitting...\n", ack);
            }
        }
    }

    if (!delivered)
        printf("\nFailed: No valid ACK after %d attempts.\n", max_attempts);
    // ====================================

    close(sock);
    return 0;
}
