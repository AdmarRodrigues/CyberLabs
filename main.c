#include <errno.h>
#include <stdio.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>


int main() {
    struct addrinfo hints, *res;
    char ipstr[INET6_ADDRSTRLEN];
    
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    //hints.ai_flags = AI_PASSIVE;

    int status = getaddrinfo("178.33.250.62", "80", &hints, &res);
    printf("status: %d\n", status);

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    printf("fd: %d\n", sockfd);

    int c = connect(sockfd,res->ai_addr, res->ai_addrlen);
    if (c == 0) {
        printf("SUCESSO ! - %d\n", c);
    }else {
        printf("%d, %s\n", c, strerror(errno));
    }
    freeaddrinfo(res);
    close(sockfd);


    return 0;

}
