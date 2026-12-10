#include "protocol.h"

int init_sockets(void) {
#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    int result = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (result != 0) {
        error_handler("Errore in WSAStartup().");
        return -1;
    }
#endif
    return 0;
}

void cleanup_sockets(void) {
#if defined WIN32 || defined _WIN32
    WSACleanup();
#endif
}

void error_handler(const char *error_message) {
    printf("%s\n", error_message);
}

int parse_port(const char *port_str, uint16_t *out_port) {
    if (port_str == NULL || out_port == NULL || *port_str == '\0') {
        return -1;
    }

    if (*port_str < '0' || *port_str > '9') {
        return -1;
    }

    char *endptr = NULL;
    errno = 0;
    long val = strtol(port_str, &endptr, 10);

    if (errno != 0 || *endptr != '\0' || val < 1 || val > 65535) {
        return -1;
    }

    *out_port = (uint16_t)val;
    return 0;
}

int resolve_hostname(const char *hostname, struct in_addr *out_addr) {
    if (hostname == NULL || out_addr == NULL || *hostname == '\0') {
        return -1;
    }

    struct hostent *he = gethostbyname(hostname);
    if (he == NULL || he->h_addr_list == NULL || he->h_addr_list[0] == NULL) {
        return -1;
    }

    memcpy(out_addr, he->h_addr_list[0], sizeof(struct in_addr));
    return 0;
}

void resolve_ip_to_hostname(struct in_addr addr, char *host_buf, size_t buf_len) {
    struct hostent *he = gethostbyaddr((const char *)&addr, sizeof(addr), AF_INET);
    if (he != NULL && he->h_name != NULL) {
        snprintf(host_buf, buf_len, "%s", he->h_name);
    } else {
        /* Fallback all'indirizzo IP se il reverse DNS non ha un record PTR */
        snprintf(host_buf, buf_len, "%s", inet_ntoa(addr));
    }
}

int send_udp_string(int sock, const char *str, const struct sockaddr_in *dest_addr, socklen_t addr_len) {
    int len = (int)strlen(str) + 1;
    int sent = sendto(sock, str, len, 0, (const struct sockaddr *)dest_addr, addr_len);
    if (sent < 0) {
        return -1;
    }
    return sent;
}

int recv_udp_string(int sock, char *buf, int max_len, struct sockaddr_in *src_addr, socklen_t *addr_len) {
    int received = recvfrom(sock, buf, max_len - 1, 0, (struct sockaddr *)src_addr, addr_len);
    if (received < 0) {
        return -1;
    }
    buf[received] = '\0';
    return received;
}
