
#include "search_engine.h"
// find и npos;
// find - метод класса std::string, который ищет подстроку в строке и возвращает позицию первого вхождения.
// npos - специальное значение, используемое для обозначения "не найдено" при поиске подстроки в строке. Оно представляет собой максимальное значение типа size_t и используется для проверки, было ли найдено совпадение.

// Функция для подсчета количества совпадений строки поиска в одной строке документа
int countInLine(const std::string& line, const std::string& ask) {
    if (ask.empty()) {
        return 0; // Если строка поиска пустая, возвращаем 0
    }

    int count = 0;
    size_t pos = line.find(ask); // Ищем первое совпадение с начала строки

    // Пока совпаденеи найдено (npos означает, что не найдено)
    while (pos != std::string::npos) {
        count++;
        // pos + ask.size() - сдвиг на длину найденного слова, чтобы цикл while не находил одно и то же место бесконечно.
        pos = line.find(ask, pos + ask.size()); // Ищем следующее совпадение сразу после текущего
    }
    return count;
}

// Функция для поиска строки в одном документе
SearchResult searchInDocument(const Document& doc, const std::string& ask) {
    SearchResult result;
    result.filename = doc.filename; // Устанавливаем имя файла в результат поиска

    for (int i = 0; i < doc.lines.size(); i++) {
        int matchesInLine = countInLine(doc.lines[i], ask); // Считаем количество совпадений в текущей строке
        
        if (matchesInLine > 0) {
            result.matches += matchesInLine; // Увеличиваем общее количество совпадений
            result.lineNumbers.push_back(i+1); // Добавляем номер строки (начиная с 1) в список номеров строк с совпадениями
        }
    }

    return result;
}

// Функция для поиска строки в нескольких документах
std::vector<SearchResult> searchAll(const std::vector<Document>& docs, const std::string& ask) {
    std::vector<SearchResult> results;

    for (int i = 0; i < docs.size(); i++) {
        SearchResult res = searchInDocument(docs[i], ask); // Выполняем поиск в текущем документе

        if (res.matches > 0) {
            results.push_back(res); // Если есть совпадения, добавляем результат в список результатов
        }
    }

    return results;
}

