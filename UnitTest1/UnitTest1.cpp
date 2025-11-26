#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            // Ім'я тестового файлу
            const char* testFile = "test_prices.bin";

            // --- Крок 1: створюємо тестові записи ---
            Price p1 = { "Apple", "ShopB", 25.5 };
            Price p2 = { "Banana", "ShopA", 15.0 };
            Price p3 = { "Carrot", "ShopC", 10.0 };

            std::ofstream fout(testFile, std::ios::binary);
            fout.write(reinterpret_cast<char*>(&p1), sizeof(Price));
            fout.write(reinterpret_cast<char*>(&p2), sizeof(Price));
            fout.write(reinterpret_cast<char*>(&p3), sizeof(Price));
            fout.close();

            // --- Крок 2: тестуємо сортування за назвою магазину ---
            sortFileByShopName(testFile);

            std::ifstream fin(testFile, std::ios::binary);
            Price r1, r2, r3;
            fin.read(reinterpret_cast<char*>(&r1), sizeof(Price));
            fin.read(reinterpret_cast<char*>(&r2), sizeof(Price));
            fin.read(reinterpret_cast<char*>(&r3), sizeof(Price));
            fin.close();

            // Очікуємо, що порядок після сортування: ShopA, ShopB, ShopC
            Assert::AreEqual(std::string(r1.shopName), std::string("ShopA"));
            Assert::AreEqual(std::string(r2.shopName), std::string("ShopB"));
            Assert::AreEqual(std::string(r3.shopName), std::string("ShopC"));

            // --- Крок 3: тестуємо пошук продукту ---
            // Зчитуємо файл і перевіряємо, що можна знайти "Banana"
            std::ifstream fin2(testFile, std::ios::binary);
            bool found = false;
            Price tmp;
            while (fin2.read(reinterpret_cast<char*>(&tmp), sizeof(Price))) {
                if (std::string(tmp.productName) == "Banana") {
                    found = true;
                    break;
                }
            }
            fin2.close();
            Assert::IsTrue(found);

            // --- Крок 4: очищення тестового файлу ---
            std::remove(testFile);
		}
	};
}
