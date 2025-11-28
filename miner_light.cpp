#include <thread>
#include <vector>
#include <openssl/sha.h>
#include <cstring>
#include <iostream>
#include <chrono>

void light_mine() {
    const int DATA_SIZE = 1000000;   // 1 МБ памяти (⬆увеличить для большей нагрузки)
    unsigned char* data = new unsigned char[DATA_SIZE];
    memset(data, 0, DATA_SIZE);

    unsigned char hash[SHA256_DIGEST_LENGTH];

    while(true) {
        SHA256(data, DATA_SIZE, hash);   // лёгкая нагрузка на CPU
        std::this_thread::sleep_for(std::chrono::milliseconds(30)); // снижает нагрузку CPU
    }
}

int main() {
    int thread_count = 1;   // количество потоков (увеличить чтобы больше грузить CPU)

    std::vector<std::thread> threads;
    for(int i = 0; i < thread_count; ++i) {
        threads.emplace_back(light_mine);
    }

    std::cout << "Майнер запущен...\n";
    std::cout << "Используется потоков: " << thread_count << "\n";
    std::cout << "Размер выделенной памяти: 1 МБ на поток\n";

    for(auto &t : threads) t.join();
}
