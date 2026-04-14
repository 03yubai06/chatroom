#include "common.h"

SOCKET sock;
bool running = true;

void receive_messages() {
    char buffer[BUFFER_SIZE];
    while (running) {
        int bytes = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            if (bytes == 0) {
                std::cout << "\n[Server closed connection]" << std::endl;
            } else {
                print_socket_error("recv() error");
            }
            running = false;
            break;
        }
        buffer[bytes] = '\0';
        std::cout << buffer << std::flush;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <server_ip> <port>" << std::endl;
        return 1;
    }

    const char* server_ip = argv[1];
    int port = std::stoi(argv[2]);

    if (!initialize_sockets()) {
        std::cerr << "Failed to initialize sockets." << std::endl;
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        print_socket_error("socket() failed");
        cleanup_sockets();
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address / Address not supported" << std::endl;
        closesocket(sock);
        cleanup_sockets();
        return 1;
    }

    if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        print_socket_error("connect() failed");
        closesocket(sock);
        cleanup_sockets();
        return 1;
    }

    std::cout << "Connected to " << server_ip << ":" << port << std::endl;
    std::thread receiver(receive_messages);

    std::string input;
    while (running && std::getline(std::cin, input)) {
        input += "\n";
        if (send(sock, input.c_str(), input.size(), 0) == SOCKET_ERROR) {
            print_socket_error("send() failed");
            break;
        }
        if (input == "/quit\n") {
            running = false;
            break;
        }
    }

    running = false;
    if (receiver.joinable()) {
        receiver.join();
    }
    closesocket(sock);
    cleanup_sockets();
    return 0;
}
