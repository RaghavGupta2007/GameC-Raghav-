#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define BUFFER_SIZE 256

/* Send a message to a client */
void sendMessage(int socket, const char *message)
{
    send(socket, message, strlen(message), 0);
}

/* Receive one character: H or T */
char receiveChoice(int socket)
{
    char choice;

    if (recv(socket, &choice, 1, 0) <= 0)
        return '\0';

    return choice;
}

int main(void)
{
    int serverSocket, clientSocket[2];
    struct sockaddr_in serverAddress;
    socklen_t addressLength = sizeof(serverAddress);

    char choice[2];
    char message[BUFFER_SIZE];

    /* Create TCP socket */
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    /* Configure server address */
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(PORT);

    /* Allow reuse of the port */
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    /* Bind socket */
    if (bind(serverSocket, (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0) {
        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    /* Listen for two clients */
    if (listen(serverSocket, 2) < 0) {
        perror("Listen failed");
        close(serverSocket);
        return 1;
    }

    printf("Matching Pennies Server Started\n");
    printf("Waiting for two players on port %d...\n", PORT);

    /* Accept two clients */
    for (int i = 0; i < 2; i++) {
        clientSocket[i] = accept(serverSocket,
                                 (struct sockaddr *)&serverAddress,
                                 &addressLength);

        if (clientSocket[i] < 0) {
            perror("Client connection failed");

            for (int j = 0; j < i; j++)
                close(clientSocket[j]);

            close(serverSocket);
            return 1;
        }

        printf("Player %d connected.\n", i + 1);
    }

    /* Ask both players for their choices */
    for (int i = 0; i < 2; i++) {
        snprintf(message, sizeof(message),
                 "You are Player %d. Choose H (Heads) or T (Tails): ",
                 i + 1);

        sendMessage(clientSocket[i], message);
    }

    /* Collect choices without revealing them */
    for (int i = 0; i < 2; i++) {
        choice[i] = receiveChoice(clientSocket[i]);

        if (choice[i] != 'H' && choice[i] != 'T') {
            printf("Player %d disconnected or sent invalid input.\n",
                   i + 1);

            for (int j = 0; j < 2; j++)
                close(clientSocket[j]);

            close(serverSocket);
            return 1;
        }

        printf("Player %d submitted a choice.\n", i + 1);
    }

    /* Determine the winner */
    int player1Wins = (choice[0] == choice[1]);

    printf("\nPlayer 1 chose: %c\n", choice[0]);
    printf("Player 2 chose: %c\n", choice[1]);

    if (player1Wins) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }

    /* Send results to both players */
    for (int i = 0; i < 2; i++) {
        snprintf(message, sizeof(message),
                 "\nResults:\n"
                 "Player 1: %c\n"
                 "Player 2: %c\n"
                 "%s\n",
                 choice[0], choice[1],
                 player1Wins
                    ? "Player 1 wins!"
                    : "Player 2 wins!");

        sendMessage(clientSocket[i], message);
        close(clientSocket[i]);
    }

    close(serverSocket);

    return 0;
}