
#include "structures.h"
#include "string"
#include <vector>

// Функция для получения папки с файлами от пользователя
std::string getPathUser(); 

// Функция для получения строки от пользователя
std::string searchAskUser();

// Функция вывода результата поиска строки по файлам
void printRes(const std::vector<SearchResult>& results, const std::string& ask);