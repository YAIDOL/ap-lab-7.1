#include "pch.h"
#include "CppUnitTest.h"

// Підключаємо файл програми так само, як у прикладі 5.0.
#include "../int/interation.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest71
{
    TEST_CLASS(UnitTest71)
    {
    public:
        TEST_METHOD(TestCalc)
        {
            const int rowCount = 3;
            const int colCount = 6;

            // Є додатні кратні 3, від'ємні числа та нуль.
            int data[rowCount][colCount] =
            {
                { -21, -3,  0,   3,  4, 6 },
                {   9, 10, 12, -12, 15, 1 },
                {  18, 21, 24,  -6, -1, 2 }
            };

            // Функція приймає int**, тому створюємо вказівники на рядки.
            int* a[rowCount];
            for (int i = 0; i < rowCount; i++)
                a[i] = data[i];

            // Початкові значення навмисно ненульові:
            // Calc має сама обнулити S і k перед обчисленням.
            int S = 100;
            int k = 100;

            Calc(a, rowCount, colCount, S, k);

            // 3 + 6 + 9 + 12 + 15 + 18 + 21 + 24 = 108.
            Assert::AreEqual(108, S);

            // 8 додатних кратних 3 та один нуль — разом 9.
            Assert::AreEqual(9, k);

            int expected[rowCount][colCount] =
            {
                { -21, -3, 0,   0,  4, 0 },
                {   0, 10, 0, -12,  0, 1 },
                {   0,  0, 0,  -6, -1, 2 }
            };

            // Перевіряємо і заміну потрібних елементів нулями,
            // і збереження решти елементів без змін.
            for (int i = 0; i < rowCount; i++)
                for (int j = 0; j < colCount; j++)
                    Assert::AreEqual(expected[i][j], a[i][j]);
        }

        TEST_METHOD(TestCalcWithoutMatches)
        {
            int data[2][3] =
            {
                { -21, -3, -6 },
                {   2,  4,  5 }
            };
            int* a[2] = { data[0], data[1] };

            int S = 100;
            int k = 100;
            Calc(a, 2, 3, S, k);

            // Від'ємні кратні 3 не підходять, додатні тут не кратні 3.
            Assert::AreEqual(0, S);
            Assert::AreEqual(0, k);

            int expected[2][3] =
            {
                { -21, -3, -6 },
                {   2,  4,  5 }
            };

            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 3; j++)
                    Assert::AreEqual(expected[i][j], a[i][j]);
        }

        TEST_METHOD(TestSort)
        {
            const int rowCount = 9;
            const int colCount = 6;

            // Повторення в перших двох рядках потрібні,
            // щоб перевірити всі три ключі сортування.
            int data[rowCount][colCount] =
            {
                {   6,  12,   6,  12,  -3,   6 },
                {   9,   3,   9,   3,  15,  12 },
                {   6,   9,  -3,   3,   0,   6 },
                { -21, -20, -19, -18, -17, -16 },
                { -15, -14, -13, -12, -11, -10 },
                {  -9,  -8,  -7,  -6,  -5,  -4 },
                {  -3,  -2,  -1,   0,   1,   2 },
                {   3,   4,   5,   6,   7,   8 },
                {   9,  10,  11,  12,  13,  24 }
            };

            int* a[rowCount];
            for (int i = 0; i < rowCount; i++)
                a[i] = data[i];

            Sort(a, rowCount, colCount);

            // Очікуваний порядок початкових стовпчиків: 4, 2, 6, 3, 1, 5.
            int expected[rowCount][colCount] =
            {
                {  12,  12,   6,   6,   6,  -3 },
                {   3,   3,  12,   9,   9,  15 },
                {   3,   9,   6,  -3,   6,   0 },
                { -18, -20, -16, -19, -21, -17 },
                { -12, -14, -10, -13, -15, -11 },
                {  -6,  -8,  -4,  -7,  -9,  -5 },
                {   0,  -2,   2,  -1,  -3,   1 },
                {   6,   4,   8,   5,   3,   7 },
                {  12,  10,  24,  11,   9,  13 }
            };

            // Перевіряємо всю матрицю: мають переміщуватися цілі стовпчики.
            for (int i = 0; i < rowCount; i++)
                for (int j = 0; j < colCount; j++)
                    Assert::AreEqual(expected[i][j], a[i][j]);
        }
    };
}
