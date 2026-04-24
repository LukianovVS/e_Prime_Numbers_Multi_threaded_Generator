#include <charconv>
#include <cstdint>
#include <cstring>
#include <thread>

#include "thread_num_gen.h"

// Инициализация статических членов для класса PrimeWorker
int PrimeWorker::instance_counter = 0;
std::ofstream PrimeWorker::result_file;
uint32_t PrimeWorker::last_check_num = 0;
uint32_t PrimeWorker::range_limit = 0;
bool PrimeWorker::is_inited = false;
std::mutex PrimeWorker::thr_mutex;
uint32_t PrimeWorker::prime_found_cntr = 0;

// вспомогательные функции

const uint32_t MAX_NUMBER = 1000000; // ограничения



bool parse_arg_to_uint32(int argc, char* argv[], uint32_t& result) {
    if (2 != argc) {
        return false;
    }
    
    const char* str = argv[1]; // здесь количество простых чисел 
    if (str == nullptr || str[0] == '\0') {
        return false;
    }
    
    const char* end = str + std::strlen(str);
    auto [ptr, ec] = std::from_chars(str, end, result);
    
    // Проверка успешности преобразования
    if (ec != std::errc()) {
        return false;
    }
    
    // Проверка, что все символы были использованы
    if (ptr != end) {
        return false;
    }
    
    // Проверка диапазона
    if (result > MAX_NUMBER || result < 1) {
        return false;
    }
    

    return true;
}

// основная функция

int main(int argc, char** argv){
    uint32_t limit;
    if (!parse_arg_to_uint32(argc, argv, limit)) {
        std::cerr << "Error: Invalid argument.\n"
                  << "Usage: " << argv[0] << " <count>\n"
                  << "  <count> - number of prime numbers to find (1 - " << MAX_NUMBER << ")\n"
                  << "Example: " << argv[0] << " 100000" << std::endl;
        return 1;
    }
    
    std::cout << "Finding first " << limit << " prime numbers..." << std::endl;
    
        // Инициализация PrimeWorker
    PrimeWorker::setup(limit);
    
    // Создаем два экземпляра класса
    PrimeWorker worker1;
    PrimeWorker worker2;
    
    // Запускаем потоки
    std::thread thread1(&PrimeWorker::start_thread, &worker1);
    std::thread thread2(&PrimeWorker::start_thread, &worker2);
    
    // Ждем завершения потоков
    thread1.join();
    thread2.join();
    
    std::cout << "end of thread" << std::endl;
    
    // Закрываем общий файл
    PrimeWorker::exit();
    
    
    
    return 0;
}