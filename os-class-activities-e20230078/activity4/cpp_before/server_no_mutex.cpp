#include <arpa/inet.h>
#include <chrono>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>

const int PORT = 9001;
const std::string FILE_NAME = "shared_score.txt";

int update_score(const std::string& name) {
    std::ifstream input(FILE_NAME);
    int score = 0;
    if (input.is_open()) {
        input >> score;
        input.close();
    } else {
        std::cerr << "[Warning] Could not open " << FILE_NAME << " for reading. Starting from 0." << std::endl;
    }

    // Artificial delay to make the race condition visible
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    score++;

    std::ofstream output(FILE_NAME);
    if (!output.is_open()) {
        std::cerr << "[Error] Failed to open " << FILE_NAME << " for writing!" << std::endl;
        return -1;
    }
    output << score << std::endl;
    output.close();

    std::cout << name << " updated score to " << score << std::endl;
    return score;
}

void handle_client(int client_socket) {
    char buffer[1024] = {0};
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        close(client_socket);
        return;
    }

    std::string name(buffer);
    int score = update_score(name);
    std::string reply = "Score is now " + std::to_string(score) + "\n";

    send(client_socket, reply.c_str(), reply.size(), 0);
    close(client_socket);
}

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed (port 9001 may already be in use)");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 20) < 0) {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    std::cout << "C++ no-mutex server running on port " << PORT << std::endl;

    while (true) {
        int client_socket = accept(server_fd, nullptr, nullptr);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        std::thread(handle_client, client_socket).detach();
    }

    close(server_fd);
    return 0;
}
