#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <string>
#include "price.h"

void addRecordsToFile(const std::string& filename);

// виконує перестановки прямо в файлі.
void sortFileByShopName(const std::string& filename);

void searchProductInFile(const std::string& filename);

#endif
