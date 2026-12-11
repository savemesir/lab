#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd, opt = 1;
    struct sockaddr_in addr;
    char in[100], out[100];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); return 1; }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server listening on 127.0.0.1:8080...\n");
    fflush(stdout);

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) { perror("accept"); close(server_fd); return 1; }

    memset(in, 0, sizeof(in));
    int bytes = read(client_fd, in, sizeof(in) - 1);
    if (bytes > 0) {
        in[bytes] = '\0';
        in[strcspn(in, "\r\n")] = '\0';

        // -----------------------------------------
        int n = atoi(in);
        snprintf(out, sizeof(out), "Square = %d", n * n);
        // -----------------------------------------

        send(client_fd, out, strlen(out), 0);
    }

    close(client_fd);
    close(server_fd);
    return 0;
}
