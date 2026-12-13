#include "file_loader.h"
#include "search_engine.h"
#include "cli.h"

#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    
    std::setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleCP(65001);       // Ввод русского тескта в UTF-8 на Windows
    SetConsoleOutputCP(65001);  // Вывод русского тескта в UTF-8 на Windows
#endif

    std::cout << "Для того , чтобы завершить работу программы напишите в терминале /exit " << std::endl;
    
    std::string dirPath = getPathUser(); // Получение пути к папке с файлами
    // Пользователь ввел "/exit"
    if (dirPath == "/exit") {
        std::cout << "Работа завершена" << std::endl;
        return 0;
    }
    std::vector<Document> docs = loadAllDocuments(dirPath); // Загрузка всех документов в программу
    
    // Если в папке нет .txt файлов
    if (docs.empty()) {
        std::cout << "В указанной директории нет .txt файлов." << std::endl;
        return 0;
    }

    std::cout << "Загружено файлов: " << docs.size() << std::endl;

    // Программа работает до тех пор, пока пользователь не напишет "/exit"
    while (true) {
        std::string ask = searchAskUser(); // Получение строки от пользователя для дальнейшего поиска

        if (ask == "/exit") {
            std::cout << "Работа завершена" << std::endl;
            break;
        }

        std::vector<SearchResult> results = searchAll(docs, ask); // Поиск введённой строки по всем файлам
        printRes(results, ask); // Вывод результатов поиска
    }

    return 0;
}