#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in addr;
    char in[100], out[100];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return 1; }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(sock);
        return 1;
    }

    printf("Enter input: ");
    fgets(in, sizeof(in), stdin);
    in[strcspn(in, "\r\n")] = '\0';

    send(sock, in, strlen(in), 0);

    memset(out, 0, sizeof(out));
    int bytes = read(sock, out, sizeof(out) - 1);
    if (bytes > 0) {
        out[bytes] = '\0';
        printf("Server reply: %s\n", out);
    }

    close(sock);
    return 0;
}
