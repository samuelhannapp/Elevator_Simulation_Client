#pragma once
#pragma once
SOCKET initUdp(unsigned short bindPort);
void start_connection();
void closeUdp();
bool sendUdp(SOCKET sock, const std::string& message, const sockaddr_in& destAddr);
void send_message(int message);
std::string receiveUdp(SOCKET sock, sockaddr_in& senderAddr);
void update_states();
