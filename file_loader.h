
#include "structures.h"
#include <string>
#include <vector>

// Проверка, существует ли директория по указанному пути dirPath и является ли она именно директрией (возвращет true или false)
bool isDirectoryValid(const std::string& dirPath);

// Получение списка путей к текстовым файлам в указанной директории dirPath (возвращает вектор строк с полными путями к файлам)
// с защитой от изменения dirPath (const std::string& dirPath)
std::vector<std::string> getTextFilePaths(const std::string& dirPath);

// Загрузка содержимого одного текстового файла по указанному пути filePath 
// (возвращает структуру Document с именем файла, полным путем и содержимым построчно)
Document loadSingleDocument(const std::string& filePath);

// Объединение всех предыдущих функций. Получает список путей к текстовым файлам в указанной директории dirPath, 
// загружает содержимое каждого файла и возвращает вектор структур Document  
std::vector<Document> loadAllDocuments(const std::string& dirPath);