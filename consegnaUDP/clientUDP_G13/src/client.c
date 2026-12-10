#include "protocol.h"

/* Legge una riga da stdin rimuovendo '\r' e '\n' */
static int read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return -1;
    }
    size_t len = strcspn(buf, "\r\n");
    if (buf[len] == '\0' && len == size - 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
    buf[len] = '\0';
    return 0;
}

/* 7) Visualizza sullo std output ogni vocale maiuscola ricevuta dal server */
static void print_uppercase_vowels(const char *str) {
    printf("Vocali maiuscole ricevute: ");
    for (size_t i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            putchar(str[i]);
        }
    }
    printf("\n");
}

int main(void) {
    if (init_sockets() < 0) {
        return -1;
    }

    char host_input[BUF_SIZE];
    char port_input[BUF_SIZE];

    /* Lettura da tastiera del nome dell'host e del numero di porta del Server */
    printf("Inserisci il nome dell'host del server (es. localhost o 127.0.0.1): ");
    if (read_line(host_input, sizeof(host_input)) < 0 || host_input[0] == '\0') {
        error_handler("Nome host non valido.");
        cleanup_sockets();
        return -1;
    }

    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;

    if (resolve_hostname(host_input, &sad.sin_addr) < 0) {
        error_handler("Impossibile risolvere il nome dell'host del server.");
        cleanup_sockets();
        return -1;
    }

    uint16_t port = 0;
    printf("Inserisci il numero di porta del server: ");
    if (read_line(port_input, sizeof(port_input)) < 0 || parse_port(port_input, &port) < 0) {
        error_handler("Numero di porta non valido.");
        cleanup_sockets();
        return -1;
    }
    sad.sin_port = htons(port);

    /* Creazione della socket UDP */
    int c_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (c_socket < 0) {
        error_handler("Creazione della socket UDP fallita.");
        cleanup_sockets();
        return -1;
    }

    socklen_t server_len = sizeof(sad);

    /* 1) Il client contatta il server inviando un messaggio iniziale a piacere */
    if (send_udp_string(c_socket, INITIAL_MSG, &sad, server_len) < 0) {
        error_handler("Errore nell'invio del messaggio iniziale al server.");
        closesocket(c_socket);
        cleanup_sockets();
        return -1;
    }

    /* 4) Il client riceve la stringa "OK" e la visualizza sullo std output */
    char recv_buf[BUF_SIZE];
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);

    if (recv_udp_string(c_socket, recv_buf, BUF_SIZE, &from_addr, &from_len) < 0) {
        error_handler("Errore nella ricezione della conferma dal server.");
        closesocket(c_socket);
        cleanup_sockets();
        return -1;
    }
    printf("%s\n", recv_buf);

    /* Ciclo di invio stringhe: punti 5, 7 e 8 */
    char input_str[BUF_SIZE];
    while (1) {
        /* 5) Il client legge una stringa di caratteri alfanumerici dallo std input */
        printf("Inserisci una stringa alfanumerica (invio vuoto per terminare): ");
        if (read_line(input_str, sizeof(input_str)) < 0) {
            break;
        }

        /* 8) Se l'utente inserisce la stringa vuota, il client termina */
        if (input_str[0] == '\0') {
            break;
        }

        if (send_udp_string(c_socket, input_str, &sad, server_len) < 0) {
            error_handler("Errore durante l'invio della stringa al server.");
            break;
        }

        from_len = sizeof(from_addr);
        if (recv_udp_string(c_socket, recv_buf, BUF_SIZE, &from_addr, &from_len) < 0) {
            error_handler("Errore durante la ricezione della risposta dal server.");
            break;
        }

        /* 7) Visualizza sullo std output ogni vocale maiuscola ricevuta dal server */
        print_uppercase_vowels(recv_buf);
    }

    closesocket(c_socket);
    cleanup_sockets();
    return 0;
}
