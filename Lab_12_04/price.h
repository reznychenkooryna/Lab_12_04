#ifndef PRICE_H
#define PRICE_H

struct Price {
    char productName[50];
    char shopName[50];
    double priceUAH;
};

void inputRecord(Price& p);
void printRecord(const Price& p);

#endif
