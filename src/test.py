#!/usr/bin/env python3
import sys
import math
from collections import Counter

def is_prime(n):
    """Проверка, является ли число простым"""
    if n <= 1:
        return False
    if n <= 3:
        return True
    if n % 2 == 0 or n % 3 == 0:
        return False
    
    i = 5
    while i * i <= n:
        if n % i == 0 or n % (i + 2) == 0:
            return False
        i += 6
    
    return True

def generate_primes_up_to(limit):
    """Генерация списка простых чисел до limit включительно"""
    if limit < 2:
        return []
    
    sieve = [True] * (limit + 1)
    sieve[0] = sieve[1] = False
    
    for i in range(2, int(limit**0.5) + 1):
        if sieve[i]:
            for j in range(i*i, limit + 1, i):
                sieve[j] = False
    
    return [i for i in range(2, limit + 1) if sieve[i]]

def read_numbers_from_file(filename):
    """Чтение чисел из файла"""
    try:
        with open(filename, "r") as file:
            content = file.read().strip()
    except FileNotFoundError:
        return None, f"Error: {filename} not found"
    except Exception as e:
        return None, f"Error reading {filename}: {e}"
    
    if not content:
        return [], None
    
    try:
        numbers = list(map(int, content.split()))
        return numbers, None
    except ValueError:
        return None, f"Error: {filename} contains non-numeric values"

def check_result_file(limit):
    """Проверка файла Result.txt на корректность"""
    numbers, error = read_numbers_from_file("Result.txt")
    
    if error:
        print(error)
        return False
    
    if numbers is None:
        print("Error: Failed to read Result.txt")
        return False
    
    if not numbers:
        print("Error: Result.txt is empty")
        return False
    
    # Генерируем эталонный список простых чисел
    expected_primes = generate_primes_up_to(limit)
    
    # Проверка на совпадение
    if numbers != expected_primes:
        # Находим отличия для детального отчета
        missing = set(expected_primes) - set(numbers)
        extra = set(numbers) - set(expected_primes)
        
        if missing:
            print(f"Error: Missing prime numbers in Result.txt: {sorted(missing)}")
        if extra:
            print(f"Error: Extra numbers in Result.txt: {sorted(extra)}")
        
        # Проверка на дубликаты
        if len(numbers) != len(set(numbers)):
            duplicates = [num for num, count in Counter(numbers).items() if count > 1]
            print(f"Error: Duplicate numbers in Result.txt: {duplicates}")
        
        # Проверка на сортировку
        if numbers != sorted(numbers):
            print("Error: Numbers in Result.txt are not sorted in ascending order")
        
        return False
    
    return True

def check_thread_file(filename):
    """Проверка отдельного файла потока на упорядоченность и отсутствие дубликатов"""
    numbers, error = read_numbers_from_file(filename)
    
    if error:
        print(error)
        return False, set()
    
    if numbers is None:
        print(f"Error: Failed to read {filename}")
        return False, set()
    
    # Проверка на дубликаты внутри файла
    if len(numbers) != len(set(numbers)):
        duplicates = [num for num, count in Counter(numbers).items() if count > 1]
        print(f"Error: Duplicate numbers in {filename}: {duplicates}")
        return False, set(numbers)
    
    # Проверка на сортировку по возрастанию
    if numbers != sorted(numbers):
        print(f"Error: Numbers in {filename} are not sorted in ascending order")
        return False, set(numbers)
    
    return True, set(numbers)

def check_thread_files():
    """Проверка файлов Thread1.txt и Thread2.txt"""
    print("Checking Thread1.txt and Thread2.txt...")
    
    # Проверяем каждый файл отдельно
    thread1_ok, thread1_set = check_thread_file("Thread1.txt")
    thread2_ok, thread2_set = check_thread_file("Thread2.txt")
    
    if not thread1_ok or not thread2_ok:
        return False
    
    # Проверка на пересечение множеств (отсутствие дубликатов между файлами)
    intersection = thread1_set & thread2_set
    if intersection:
        print(f"Error: Duplicate numbers between Thread1.txt and Thread2.txt: {sorted(intersection)}")
        return False
    
    # Проверяем, что объединение множеств соответствует Result.txt
    result_numbers, error = read_numbers_from_file("Result.txt")
    
    if error:
        print(error)
        return False
    
    if result_numbers is None:
        print("Error: Failed to read Result.txt for comparison")
        return False
    
    result_set = set(result_numbers)
    thread_union = thread1_set | thread2_set
    
    if result_set != thread_union:
        # Числа, которые есть в Result, но отсутствуют в Thread файлах
        missing_in_threads = result_set - thread_union
        if missing_in_threads:
            print(f"Error: Numbers in Result.txt but not in Thread files: {sorted(missing_in_threads)}")
        
        # Числа, которые есть в Thread файлах, но отсутствуют в Result
        extra_in_threads = thread_union - result_set
        if extra_in_threads:
            print(f"Error: Numbers in Thread files but not in Result.txt: {sorted(extra_in_threads)}")
        
        return False
    
    print(f"Thread files OK: Thread1 has {len(thread1_set)} numbers, Thread2 has {len(thread2_set)} numbers")
    return True

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python check_result.py <N>")
        print("  <N> - upper limit for prime numbers check")
        sys.exit(1)
    
    try:
        N = int(sys.argv[1])
    except ValueError:
        print(f"Error: '{sys.argv[1]}' is not a valid integer")
        sys.exit(1)
    
    if N < 2:
        print("Error: N must be >= 2")
        sys.exit(1)
    
    print(f"Checking results for prime numbers up to {N}...")
    print("-" * 50)
    
    # Проверка Result.txt
    print("1. Checking Result.txt...")
    result_ok = check_result_file(N)
    
    # Проверка Thread файлов
    print("\n2. Checking Thread files...")
    threads_ok = check_thread_files()
    
    print("-" * 50)
    
    if result_ok and threads_ok:
        print("Result: ok")
        sys.exit(0)
    else:
        if not result_ok:
            print("Result.txt check FAILED")
        if not threads_ok:
            print("Thread files check FAILED")
        sys.exit(1)