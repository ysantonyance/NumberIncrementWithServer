#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <ws2tcpip.h>
#include <string>
#include <sstream>
using namespace std;

#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

#define PAUSE 1000

int main(int argc, char** argv) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    system("title CLIENT SIDE");
    cout << "client process started!\n";
    Sleep(PAUSE);

    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        cout << "WSAStartup failed with error: " << iResult << "\n";
        return 11;
    }
    else {
        cout << "Winsock.dll connection successful!\n";
        Sleep(PAUSE);
    }

    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    const char* ip = "localhost";
    addrinfo* result = NULL;
    iResult = getaddrinfo(ip, DEFAULT_PORT, &hints, &result);

    if (iResult != 0) {
        cout << "getaddrinfo failed with error: " << iResult << "\n";
        WSACleanup();
        return 12;
    }
    else {
        cout << "client address and port retrieval successful!\n";
        Sleep(PAUSE);
    }

    SOCKET ConnectSocket = INVALID_SOCKET;

    for (addrinfo* ptr = result; ptr != NULL; ptr = ptr->ai_next) {
        ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);

        if (ConnectSocket == INVALID_SOCKET) {
            cout << "socket creation failed with error: " << WSAGetLastError() << "\n";
            WSACleanup();
            return 13;
        }

        iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
        if (iResult == SOCKET_ERROR) {
            closesocket(ConnectSocket);
            ConnectSocket = INVALID_SOCKET;
            continue;
        }

        cout << "client socket created successfully!\n";
        Sleep(PAUSE);
        break;
    }

    freeaddrinfo(result);

    if (ConnectSocket == INVALID_SOCKET) {
        cout << "Unable to connect to server. Check if server process is running!\n";
        WSACleanup();
        return 14;
    }
    else {
        cout << "Connection to server successful!\n";
        Sleep(PAUSE);
    }

    string input;
    char answer[DEFAULT_BUFLEN];

    cout << "\nEnter integers to send to server (enter 'q' to quit):\n";
    cout << "Example: 7 -> server will respond with 8\n";

    while (true) {
        cout << "\nEnter number: ";
        getline(cin, input);

        if (input.empty()) {
            continue;
        }

        if (input == "q" || input == "Q") {
            cout << "Closing connection...\n";
            break;
        }

        bool isValidNumber = true;
        for (char c : input) {
            if (!isdigit(c) && c != '-') {
                isValidNumber = false;
                break;
            }
        }

        if (!isValidNumber) {
            cout << "Please enter a valid integer or 'q' to quit!\n";
            continue;
        }

        iResult = send(ConnectSocket, input.c_str(), (int)input.length(), 0);
        if (iResult == SOCKET_ERROR) {
            cout << "send failed with error: " << WSAGetLastError() << "\n";
            break;
        }
        else {
            cout << "sent: " << input << " (bytes: " << iResult << ")\n";
        }

        memset(answer, 0, DEFAULT_BUFLEN);

        iResult = recv(ConnectSocket, answer, DEFAULT_BUFLEN - 1, 0);
        if (iResult > 0) {
            answer[iResult] = '\0';
            cout << "server response: " << answer << "\n";
        }
        else if (iResult == 0) {
            cout << "connection closed by server\n";
            break;
        }
        else {
            int error = WSAGetLastError();
            if (error != 10054) { 
                cout << "recv failed with error: " << error << "\n";
            }
            break;
        }
    }

    iResult = shutdown(ConnectSocket, SD_SEND);
    if (iResult == SOCKET_ERROR) {
        cout << "shutdown failed with error: " << WSAGetLastError() << "\n";
    }
    else {
        cout << "client initiating connection close.\n";
    }

    closesocket(ConnectSocket);
    WSACleanup();

    cout << "client process terminating!\n";
    return 0;
}
