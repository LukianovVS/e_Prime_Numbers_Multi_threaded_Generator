#ifndef THREAD_NUM_GEN_H
#define THREAD_NUM_GEN_H

#include <cmath>
#include <cstdint>
#include <fstream>
#include <mutex>
#include <iostream>
#include <string>

class PrimeWorker {
private:
    // статические члены
    static int instance_counter;        // для именования файлов потока
    static std::ofstream result_file;   // общий файл с результатом  
    static uint32_t last_check_num;     // последнее проверенное число 
    static uint32_t range_limit;        // диапазон целых чисел 
    static bool is_inited;              // признак успешной инициализации
    static std::mutex thr_mutex;        // Мьютекс для синхронизации доступа к общему файлу и данным 
    static uint32_t prime_found_cntr;
    
    std::ofstream thread_file;          // файл потока 
    int thread_id;                      // id потока , для отладки 
    uint32_t th_cntr_check;             // для статистики - сколько поток проверил числе
    uint32_t th_cntr_found;             // для статистики - сколько поток нашел числе

public:
    static void setup(uint32_t _limit){
        is_inited = false;
        instance_counter = 0;
        last_check_num = 0;
        range_limit = _limit;
        prime_found_cntr = 0;
        result_file.open("Result.txt", std::ios::trunc);
        if (!result_file.is_open()) {
            std::cerr << "Error: Cannot open Result.txt" << std::endl;
            return;
        }
        
        is_inited = true;
        
    }

    
    // Статический метод для закрытия общего файла
    static void exit() {
        std::cout << "total cntr found ptime num " << prime_found_cntr << std::endl;
        if (result_file.is_open()) {
            result_file.close();
        }
    }

    PrimeWorker() :th_cntr_check(0), th_cntr_found(0) {
        if(!is_inited){
            return;
        }
        // допущение - экземпляры класса создает только 1 поток 
        thread_id = ++instance_counter;
        std::string thread_filename = "Thread" + std::to_string(thread_id) + ".txt";
        thread_file.open(thread_filename);
        
        if (!thread_file.is_open()) {
            is_inited = false;
            std::cerr << "Thread " << thread_id << ": error open file " << thread_filename << std::endl;
            return;
        }
    }
    
    ~PrimeWorker(){
        thread_file.close();
        std::cout << "thread " << thread_id << ": th_cntr_check = " << th_cntr_check << "; th_cntr_found = " << th_cntr_found << std::endl;
    }



    void run() {
        uint32_t num = 0;
        if(!is_inited)
            return;
         
         // можно было бы одному потоку дать начальнео число 1, второму 2, и делать инкримент += 2.
         // но это было бы слишком просто и не интересно 
        
#if 1
        bool res_prime;
        while(true){
            // здесь долгая блокировка - мы забираем целое число , проверяем , печатаем
            {
                std::lock_guard<std::mutex> lock(thr_mutex);
                num = ++last_check_num; // выбрали следующее не проверенное число
                if(last_check_num > range_limit){
                    last_check_num = range_limit; // это не обязательно 
                    break;
                }
                
                res_prime = is_prime(num);
                if(res_prime){
                    ++prime_found_cntr;
                    result_file << num << " ";
                }
            }
            // это можно вынести из под мьютекса
            ++th_cntr_check;
            if(res_prime){
                thread_file << num << " ";  
                ++th_cntr_found;
            }
        }

#else // тут нет сорттировки ... 
        while(true) {
            {
                std::lock_guard<std::mutex> lock(thr_mutex);
                num = ++last_check_num; // выбрали следующее не проверенное число
                if(last_check_num > range_limit)
                    last_check_num = range_limit; // это не обязательно 
            }
            
            if(num > range_limit)
                break;
            
            ++th_cntr_check;
            if(is_prime(num)){
                ++th_cntr_found;
                {
                    std::lock_guard<std::mutex> lock(thr_mutex);
                    ++prime_found_cntr;
                    result_file << num << " ";
                }
                
                thread_file << num << " ";
            }
        }
#endif
        
    }

    static void start_thread(PrimeWorker* worker) {
        worker->run();
    }
    


private:
    bool is_prime(uint32_t n){
        // простой алгоритм, скопировал с 
        // https://www.geeksforgeeks.org/cpp/c-program-to-check-prime-number/
        // немного скорректировав его (выглядит не очень, но искал быстрое решение)
        if (n <= 1 || ((n > 2) && (n%2 == 0)))
            return false;
        else {
            if (n == 2) {
                return true;
            } else {
                // Check how many numbers divide 
                // n in the range 2 to sqrt(n)
                for (int i = 3; i * i <= n; i += 2) {
                    if (n % i == 0)
                        return false;
                }
            }
        }
        
        return true;
    }
};



#endif