#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <windows.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

void errorMes(char *error){
    int errorCode = WSAGetLastError();
    printf("%s : %d\n", error, errorCode);
    exit(1);
}

int main(int argc, char *argv[]){
    
    WSADATA wsaData;
    if(WSAStartup(MAKEWORD(2, 2), &wsaData) != 0){
        errorMes("WSAStartup failed");
        return 1;
    }
    
    SOCKET sock;
    unsigned short echoServPort = 7;
    char *servIP = argv[1];
    char echoBuffer[100];
    int totalBytesReceived = 0, totalBytesSent; 
    unsigned int echoStringLen;
    struct sockaddr_in echoServAddr;
    char echoString[100] = "";

    if(argc < 2){
        printf("Correct way to use: %s <localhost or IP address> \n", argv[0]);
        return 1;
    }

    sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sock == INVALID_SOCKET){
        errorMes("socket() error");
    }

    memset(&echoServAddr, 0, sizeof(echoServAddr));
    echoServAddr.sin_family = AF_INET;
    echoServAddr.sin_addr.s_addr = inet_addr(argv[1]);
    echoServAddr.sin_port = htons(echoServPort);

    if(connect(sock, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) == SOCKET_ERROR){
        errorMes("connect() failed");
        closesocket(sock);
        WSACleanup();
    }

    char quit[] = "forcequit";

    while(strstr(echoString, quit) == NULL){

        printf("Enter your message: \n");
        fgets(echoString, sizeof(echoString), stdin);
        echoString[strcspn(echoString, "\n")] = '\0';

        echoStringLen = strlen(echoString);
        totalBytesSent = send(sock, echoString, echoStringLen, 0);
            if(totalBytesSent == SOCKET_ERROR){
                errorMes("send() failed");
            }

        printf("Received Message: ");

        while(totalBytesReceived < totalBytesSent){
        
            int bytesRecv = recv(sock, echoBuffer, sizeof(echoBuffer)-1, 0);
            if(bytesRecv == SOCKET_ERROR){
                errorMes("recv() failed");
            }
            if(bytesRecv == 0){
                break;
            }
            totalBytesReceived = totalBytesReceived + bytesRecv;
            echoBuffer[bytesRecv] = '\0';

            printf("%s\n", echoBuffer);
        }

    }

    closesocket(sock);
    WSACleanup();
    exit(0);
}