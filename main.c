#include <errno.h>
#include <stdio.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>
#include <poll.h>


int main() {
    struct addrinfo hints, *res;
    char ipstr[INET6_ADDRSTRLEN];


    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;


    int status = getaddrinfo("178.33.250.62", "80", &hints, &res);
    printf("status: %d\n", status);

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
    printf("fd: %d\n", sockfd);


    int c = connect(sockfd,res->ai_addr, res->ai_addrlen);

    int is_open = 0;

    if (c == 0) {
        printf("SUCESSO ! - %d\n", c);
        is_open = 1;
    }else if (errno == EINPROGRESS) {
        struct pollfd pfd = {.fd = sockfd, .events = POLLOUT};
        if (poll(&pfd,1, 3500) == 1) {
            int error = 0;
            socklen_t len = sizeof(error);
            getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &error, &len);
            is_open = (error == 0);
        }
    }

    if (is_open == 1) {
        printf("[OPEN] %d\n", 1);
    }

    freeaddrinfo(res);
    close(sockfd);


    return 0;

}
