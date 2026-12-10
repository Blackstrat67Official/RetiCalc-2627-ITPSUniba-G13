#include "protocol.h"

#define MAX_TRACKED_CLIENTS 64

typedef struct {
    uint32_t ip;
    uint16_t port;
} ClientEndpoint;

/* Verifica se il client (IP + porta) ha gia' effettuato il contatto iniziale */
static int register_or_check_client(ClientEndpoint *clients, int *count, int *next_idx,
                                    const struct sockaddr_in *cad) {
    uint32_t ip = cad->sin_addr.s_addr;
    uint16_t port = cad->sin_port;

    for (int i = 0; i < *count; i++) {
        if (clients[i].ip == ip && clients[i].port == port) {
            return 0; /* Client gia' registrato */
        }
    }

    /* Nuovo contatto iniziale: registra in buffer circolare */
    clients[*next_idx].ip = ip;
    clients[*next_idx].port = port;
    *next_idx = (*next_idx + 1) % MAX_TRACKED_CLIENTS;
    if (*count < MAX_TRACKED_CLIENTS) {
        (*count)++;
    }
    return 1;
}

/* Converte in maiuscolo tutte le vocali presenti nella stringa */
static void convert_vowels_to_upper(char *str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
            case 'a': str[i] = 'A'; break;
            case 'e': str[i] = 'E'; break;
            case 'i': str[i] = 'I'; break;
            case 'o': str[i] = 'O'; break;
            case 'u': str[i] = 'U'; break;
            default: break;
        }
    }
}

int main(int argc, char *argv[]) {
    uint16_t port = DEFAULT_PORT;

    if (argc > 1) {
        if (parse_port(argv[1], &port) < 0) {
            printf("Porta '%s' non valida. Uso porta di default %u.\n", argv[1], DEFAULT_PORT);
            port = DEFAULT_PORT;
        }
    }

    if (init_sockets() < 0) {
        return -1;
    }

    /* Creazione della socket UDP */
    int server_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (server_socket < 0) {
        error_handler("Creazione della socket UDP fallita.");
        cleanup_sockets();
        return -1;
    }

    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = INADDR_ANY;
    sad.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0) {
        error_handler("bind() fallita.");
        closesocket(server_socket);
        cleanup_sockets();
        return -1;
    }

    printf("Server UDP in ascolto sulla porta %u...\n", port);

    ClientEndpoint clients[MAX_TRACKED_CLIENTS];
    int tracked_count = 0;
    int next_idx = 0;

    char buf[BUF_SIZE];
    char client_host[BUF_SIZE];

    /* 9) Il server rimane in attesa di ricevere altri pacchetti */
    while (1) {
        struct sockaddr_in cad;
        socklen_t client_len = sizeof(cad);

        if (recv_udp_string(server_socket, buf, BUF_SIZE, &cad, &client_len) < 0) {
            error_handler("Errore nella ricezione del datagramma.");
            continue;
        }

        int is_first_contact = register_or_check_client(clients, &tracked_count, &next_idx, &cad);

        if (is_first_contact) {
            /* 2) Visualizza il messaggio ricevuto insieme al nome dell'host del client */
            resolve_ip_to_hostname(cad.sin_addr, client_host, sizeof(client_host));
            printf("MSG ricevuto dal client con nomehost: %s - Messaggio: %s\n", client_host, buf);

            /* 3) Il server invia al client la stringa "OK" */
            if (send_udp_string(server_socket, OK_MSG, &cad, client_len) < 0) {
                error_handler("Errore nell'invio di OK al client.");
            }
        } else {
            /* 6) Converte in MAIUSCOLO ogni vocale e reinvia la stringa manipolata */
            convert_vowels_to_upper(buf);
            if (send_udp_string(server_socket, buf, &cad, client_len) < 0) {
                error_handler("Errore nell'invio della stringa elaborata al client.");
            }
        }
    }

    closesocket(server_socket);
    cleanup_sockets();
    return 0;
}
