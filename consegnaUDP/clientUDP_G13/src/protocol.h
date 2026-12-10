#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
typedef int socklen_t;
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include <errno.h>

#define DEFAULT_PORT 5193
#define BUF_SIZE 512

#define INITIAL_MSG "Ciao server"
#define OK_MSG "OK"

/* Inizializzazione e chiusura libreria socket (Windows/POSIX) */
int init_sockets(void);
void cleanup_sockets(void);
void error_handler(const char *error_message);

/* Validazione porta e risoluzione DNS (diretta e inversa) */
int parse_port(const char *port_str, uint16_t *out_port);
int resolve_hostname(const char *hostname, struct in_addr *out_addr);
void resolve_ip_to_hostname(struct in_addr addr, char *host_buf, size_t buf_len);

/* Invio e ricezione stringhe su socket UDP */
int send_udp_string(int sock, const char *str, const struct sockaddr_in *dest_addr, socklen_t addr_len);
int recv_udp_string(int sock, char *buf, int max_len, struct sockaddr_in *src_addr, socklen_t *addr_len);

#endif /* PROTOCOL_H_ */
