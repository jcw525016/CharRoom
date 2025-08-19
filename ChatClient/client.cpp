#define _WIN32_WINNT 0x0601

#include <iostream>
#include <thread>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

const char* SERVER_IP = "127.0.0.1";
const int PORT = 12345;

void receive_messages(SOCKET socket_fd) {
    char buffer[1024];
    while (true) {
        int bytes = recv(socket_fd, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        buffer[bytes] = '\0';
        std::cout << "\n[Message] " << buffer << std::endl;
        std::cout << "> ";
        std::cout.flush();
    }
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET socket_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    InetPton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(socket_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        std::cerr << "Unable to connect to server\n";
        WSACleanup();
        return 1;
    }
    
	std::string nickname;
    std::cout << "Please enter your name¡G";
    std::getline(std::cin, nickname);

    std::cout << "Connected! Enter text to start a chat. Enter /exit to leave\n";

    std::thread receiver(receive_messages, socket_fd);
	
    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        if (input == "/exit") break;
        std::string full_message = nickname + ":" + input;
        send(socket_fd, full_message.c_str(), full_message.size(), 0);
    }

    closesocket(socket_fd);
    receiver.join();
    WSACleanup();
    std::cout << "Bye Bye\n";
    return 0;
}
