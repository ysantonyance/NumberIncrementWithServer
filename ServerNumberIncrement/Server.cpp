#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <ws2tcpip.h>
#include <string>
#include <cstdlib>
using namespace std;

#pragma comment (lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

#define PAUSE 1000

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    system("title SERVER SIDE");
    cout << "server process started!\n";
    Sleep(PAUSE);

    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        cout << "WSAStartup failed with error: " << iResult << "\n";
        cout << "Winsock.dll connection failed!\n";
        return 1;
    }
    else {
        cout << "Winsock.dll connection successful!\n";
        Sleep(PAUSE);
    }

    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    struct addrinfo* result = NULL;
    iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
    if (iResult != 0) {
        cout << "getaddrinfo failed with error: " << iResult << "\n";
        WSACleanup();
        return 2;
    }
    else {
        cout << "server address and port retrieval successful!\n";
        Sleep(PAUSE);
    }

    SOCKET ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET) {
        cout << "socket creation failed with error: " << WSAGetLastError() << "\n";
        freeaddrinfo(result);
        WSACleanup();
        return 3;
    }
    else {
        cout << "server socket created successfully!\n";
        Sleep(PAUSE);
    }

    iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        cout << "bind failed with error: " << WSAGetLastError() << "\n";
        freeaddrinfo(result);
        closesocket(ListenSocket);
        WSACleanup();
        return 4;
    }
    else {
        cout << "socket binding to IP address successful!\n";
        Sleep(PAUSE);
    }

    freeaddrinfo(result);

    iResult = listen(ListenSocket, SOMAXCONN);
    if (iResult == SOCKET_ERROR) {
        cout << "listen failed with error: " << WSAGetLastError() << "\n";
        closesocket(ListenSocket);
        WSACleanup();
        return 5;
    }
    else {
        cout << "listening for client connections...\nplease start the client program! (client.exe)\n";
    }

    SOCKET ClientSocket = accept(ListenSocket, NULL, NULL);
    if (ClientSocket == INVALID_SOCKET) {
        cout << "accept failed with error: " << WSAGetLastError() << "\n";
        closesocket(ListenSocket);
        WSACleanup();
        return 6;
    }
    else {
        cout << "client connected to server successfully!\n";
        Sleep(PAUSE);
    }

    closesocket(ListenSocket);

    char recvbuf[DEFAULT_BUFLEN] = { 0 };
    int iSendResult;

    do {
        memset(recvbuf, 0, DEFAULT_BUFLEN);

        iResult = recv(ClientSocket, recvbuf, DEFAULT_BUFLEN, 0);
        if (iResult > 0) {
            recvbuf[iResult] = '\0';

            cout << "bytes received: " << iResult << "\n";
            cout << "message from client: " << recvbuf << "\n";

            int receivedNum = atoi(recvbuf);
            int responseNum = receivedNum + 1;
            string response = to_string(responseNum);

            iSendResult = send(ClientSocket, response.c_str(), (int)response.length(), 0);
            if (iSendResult == SOCKET_ERROR) {
                cout << "send failed with error: " << WSAGetLastError() << "\n";
                closesocket(ClientSocket);
                WSACleanup();
                return 7;
            }
            cout << "sent response: " << responseNum << " (bytes: " << iSendResult << ")\n";
            cout << "---\n";
        }
        else if (iResult == 0) {
            cout << "connection closed by client\n";
        }
        else {
            if (WSAGetLastError() != 10054) { 
                cout << "recv failed with error: " << WSAGetLastError() << "\n";
            }
            closesocket(ClientSocket);
            WSACleanup();
            return 8;
        }

    } while (iResult > 0);

    iResult = shutdown(ClientSocket, SD_SEND);
    if (iResult == SOCKET_ERROR) {
        cout << "shutdown failed with error: " << WSAGetLastError() << "\n";
        closesocket(ClientSocket);
        WSACleanup();
        return 9;
    }

    closesocket(ClientSocket);
    WSACleanup();

    cout << "server shutting down...\n";
    return 0;
}
