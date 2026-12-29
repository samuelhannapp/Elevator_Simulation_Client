#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "udp_client.h"
#include "commands.h"
#include "components.h"
#pragma comment(lib, "ws2_32.lib")

SOCKET clientSocket;
sockaddr_in serverAddr{};

extern int endswitch_4;
extern int endswitch_3;
extern int endswitch_2;
extern int endswitch_1;

extern int button_4_floor;
extern int button_3_floor;
extern int button_2_floor;
extern int button_1_floor;

extern int button_3_elevator;
extern int button_4_elevator;
extern int button_1_elevator;
extern int button_2_elevator;

void start_connection() {
    clientSocket = initUdp(8888);
}

SOCKET initUdp(unsigned short bindPort) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return INVALID_SOCKET;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
        WSACleanup();
        return INVALID_SOCKET;
    }

    if (bindPort > 0) {
        sockaddr_in localAddr{};
        localAddr.sin_family = AF_INET;
        localAddr.sin_port = htons(bindPort);
        localAddr.sin_addr.s_addr = INADDR_ANY;

        if (bind(sock, reinterpret_cast<sockaddr*>(&localAddr), sizeof(localAddr)) == SOCKET_ERROR) {
            std::cerr << "Bind failed: " << WSAGetLastError() << "\n";
            closesocket(sock);
            WSACleanup();
            return INVALID_SOCKET;
        }
    }

    
    clientSocket = sock;
}

void closeUdp() {
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
    }
    WSACleanup();
}

bool sendUdp(SOCKET sock, const std::string& message, const sockaddr_in& destAddr) {
    int result = sendto(
        sock,
        message.c_str(),
        static_cast<int>(message.size()),
        0,
        reinterpret_cast<const sockaddr*>(&destAddr),
        sizeof(destAddr)
    );
    return result != SOCKET_ERROR;
}
void send_message(int message) {
    if (sendUdp(clientSocket, std::to_string(message), serverAddr)) {
        std::cout << "Reply sent: " << std::to_string(message) << "\n";
    }
    else {
        std::cerr << "Reply failed: " << WSAGetLastError() << "\n";
    }
}

std::string receiveUdp() {
    char buffer[1024];
    int senderAddrSize = sizeof(serverAddr);

    int bytesReceived = recvfrom(
        clientSocket,
        buffer,
        sizeof(buffer) - 1,
        0,
        reinterpret_cast<sockaddr*>(&serverAddr),
        &senderAddrSize
    );

    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    }
    return "";
}

void update_states()
{
    while (1) {
        std::string receivedMsg = receiveUdp();
        if (!receivedMsg.empty()) {
            std::cout << "Server says: " << receivedMsg << "\n";
            switch (std::stoi(receivedMsg)) {
            case FOURHT_FLOOR_FLOOR:
                button_4_floor = 1;
                break;
            case THIRD_FLOOR_FLOOR:
                button_3_floor = 1;
                break;
            case SECOND_FLOOR_FLOOR:
                button_2_floor = 1;
                break;
            case FIRST_FLOOR_FLOOR:
                button_1_floor = 1;
                break;
            case THIRD_FLOOR_ELEVATOR:
                button_3_elevator = 1;
                break;
            case FOUR_FLOOR_ELEVATOR:
                button_4_elevator = 1;
                break;
            case FIRST_FLOOR_ELEVATOR:
                button_1_elevator = 1;
                break;
            case SECOND_FLOOR_ELEVATOR:
                button_2_elevator = 1;
                break;
            case END_STOP_1_SET:
                endswitch_1 = 1;
                break;
            case END_STOP_2_SET:
                endswitch_2 = 1;
                break;
            case END_STOP_3_SET:
                endswitch_3 = 1;
                break;
            case END_STOP_4_SET:
                endswitch_4 = 1;
                break;
            case END_STOP_1_RESET:
                endswitch_1 = 0;
                break;
            case END_STOP_2_RESET:
                endswitch_2 = 0;
                break;
            case END_STOP_3_RESET:
                endswitch_3 = 0;
                break;
            case END_STOP_4_RESET:
                endswitch_4 = 0;
                break;
            case FOURHT_FLOOR_FLOOR_RESET:
                button_4_floor = 0;
                break;
            case THIRD_FLOOR_FLOOR_RESET:
                button_3_floor = 0;
                break;
            case SECOND_FLOOR_FLOOR_RESET:
                button_2_floor = 0;
                break;
            case FIRST_FLOOR_FLOOR_RESET:
                button_1_floor = 0;
                break;
            case THIRD_FLOOR_ELEVATOR_RESET:
                button_3_elevator = 0;
                break;
            case FOUR_FLOOR_ELEVATOR_RESET:
                button_4_elevator = 0;
                break;
            case FIRST_FLOOR_ELEVATOR_RESET:
                button_1_elevator = 0;
                break;
            case SECOND_FLOOR_ELEVATOR_RESET:
                button_2_elevator = 0;
                break;
            }
        }
        else {
            std::cerr << "Receive failed: " << WSAGetLastError() << "\n";
        }
    }
}


