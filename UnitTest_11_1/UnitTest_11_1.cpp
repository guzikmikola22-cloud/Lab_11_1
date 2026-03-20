#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../Lab_11_1/Lab_11_1.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest111
{
    TEST_CLASS(UnitTest111)
    {
    private:
        // Допоміжна функція для швидкого створення тестового бінарного файлу
        void CreateTestFile(const char* filename, const double* arr, int size) {
            ofstream fout(filename, ios::binary);
            for (int i = 0; i < size; i++) {
                fout.write((char*)&arr[i], sizeof(double));
            }
            fout.close();
        }

    public:

        TEST_METHOD(TestMixedNumbers)
        {
            // 1. Тест: Змішані числа
            const char* testFile = "test_mixed.dat";
            // Від'ємні: -10, -20 (середнє = -15). Додатні: 20, 30, 10 (середнє = 20)
            double data[] = { -10.0, 20.0, -20.0, 30.0, 0.0, 10.0 };
            CreateTestFile(testFile, data, 6);

            double avgNeg = 0, avgPos = 0;
            bool hasNeg = false, hasPos = false;

            CalculateAverages(testFile, avgNeg, avgPos, hasNeg, hasPos);

            Assert::IsTrue(hasNeg, L"Має знайти від'ємні числа");
            Assert::IsTrue(hasPos, L"Має знайти додатні числа");
            Assert::AreEqual(-15.0, avgNeg, 0.0001, L"Неправильне середнє для від'ємних");
            Assert::AreEqual(20.0, avgPos, 0.0001, L"Неправильне середнє для додатних");
        }

        TEST_METHOD(TestOnlyPositive)
        {
            // 2. Тест: Тільки додатні числа
            const char* testFile = "test_pos.dat";
            // Додатні: 10, 20, 30 (середнє = 20)
            double data[] = { 10.0, 20.0, 30.0 };
            CreateTestFile(testFile, data, 3);

            double avgNeg = 0, avgPos = 0;
            bool hasNeg = false, hasPos = false;

            CalculateAverages(testFile, avgNeg, avgPos, hasNeg, hasPos);

            Assert::IsFalse(hasNeg, L"Від'ємних чисел не повинно бути");
            Assert::IsTrue(hasPos, L"Має знайти додатні числа");
            Assert::AreEqual(20.0, avgPos, 0.0001, L"Неправильне середнє для додатних");
        }

        TEST_METHOD(TestOnlyNegative)
        {
            // 3. Тест: Тільки від'ємні числа
            const char* testFile = "test_neg.dat";
            // Від'ємні: -5, -15, -10 (середнє = -10)
            double data[] = { -5.0, -15.0, -10.0 };
            CreateTestFile(testFile, data, 3);

            double avgNeg = 0, avgPos = 0;
            bool hasNeg = false, hasPos = false;

            CalculateAverages(testFile, avgNeg, avgPos, hasNeg, hasPos);

            Assert::IsTrue(hasNeg, L"Має знайти від'ємні числа");
            Assert::IsFalse(hasPos, L"Додатних чисел не повинно бути");
            Assert::AreEqual(-10.0, avgNeg, 0.0001, L"Неправильне середнє для від'ємних");
        }

        TEST_METHOD(TestOnlyZeros)
        {
            // 4. Тест: Тільки нулі (нуль не є ні додатним, ні від'ємним)
            const char* testFile = "test_zeros.dat";
            double data[] = { 0.0, 0.0, 0.0, 0.0 };
            CreateTestFile(testFile, data, 4);

            double avgNeg = 0, avgPos = 0;
            bool hasNeg = false, hasPos = false;

            CalculateAverages(testFile, avgNeg, avgPos, hasNeg, hasPos);

            Assert::IsFalse(hasNeg, L"Нуль - не від'ємне число");
            Assert::IsFalse(hasPos, L"Нуль - не додатнє число");
        }
    };
}