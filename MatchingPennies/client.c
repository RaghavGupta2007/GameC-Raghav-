#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define BUFFER_SIZE 256

int main(int argc, char *argv[])
{
    int clientSocket;
    struct sockaddr_in serverAddress;

    char message[BUFFER_SIZE];
    char choice;

    /* Server IP address */
    const char *serverIP = "127.0.0.1";

    if (argc == 2)
        serverIP = argv[1];

    /* Create TCP socket */
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    /* Configure server address */
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    if (inet_pton(AF_INET, serverIP,
                  &serverAddress.sin_addr) <= 0) {
        printf("Invalid server IP address.\n");
        close(clientSocket);
        return 1;
    }

    /* Connect to server */
    if (connect(clientSocket,
                (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0) {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    printf("Connected to Matching Pennies Server.\n");

    /* Receive prompt from server */
    int n = recv(clientSocket, message,
                 BUFFER_SIZE - 1, 0);

    if (n <= 0) {
        printf("Server disconnected.\n");
        close(clientSocket);
        return 1;
    }

    message[n] = '\0';
    printf("%s", message);

    /* Get player's choice */
    while (1) {
        if (scanf(" %c", &choice) != 1) {
            printf("Input error.\n");
            close(clientSocket);
            return 1;
        }

        if (choice == 'H' || choice == 'h' ||
            choice == 'T' || choice == 't')
            break;

        printf("Invalid choice. Enter H or T: ");
    }

    if (choice == 'h')
        choice = 'H';

    if (choice == 't')
        choice = 'T';

    /* Send choice to server */
    if (send(clientSocket, &choice, 1, 0) <= 0) {
        perror("Sending choice failed");
        close(clientSocket);
        return 1;
    }

    printf("Choice submitted. Waiting for opponent...\n");

    /* Receive game result */
    n = recv(clientSocket, message,
             BUFFER_SIZE - 1, 0);

    if (n > 0) {
        message[n] = '\0';
        printf("%s", message);
    } else {
        printf("Server disconnected before sending results.\n");
    }

    close(clientSocket);

    return 0;
}