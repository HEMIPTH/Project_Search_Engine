
#include "structures.h"
#include "string"
#include <vector>

// Функция для подсчета количества совпадений строки поиска в одной строке документа
int countInLine(const std::string& line, const std::string& ask);

// Функция для поиска строки в одном документе
SearchResult searchInDoc(const Document& doc, const std::string& ask);

// Функция для поиска строки в нескольких документах
std::vector<SearchResult> searchAll(const std::vector<Document>& docs, const std::string& ask);
