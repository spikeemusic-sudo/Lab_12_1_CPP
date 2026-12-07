#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include <cmath>
#include "../Lab_12_1_C++/FileProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab121CPP
{
	TEST_CLASS(UnitTestLab121CPP)
	{
	public:
		// Тест 1: змішаний набір дійсних чисел (додатні, нуль та від'ємні)
		TEST_METHOD(TestMixedRealNumbers)
		{
			const char* srcFile = "test_mixed_in.dat";
			const char* dstFile = "test_mixed_out.dat";

			ofstream fout(srcFile, ios::binary);
			double input[] = { 4.0, -4.5, 0.0, -0.01, 9.25, -100.25 };
			for (int i = 0; i < 6; i++)
				fout.write((char*)&input[i], sizeof(input[i]));
			fout.close();

			int count = ProcessBIN(srcFile, dstFile);
			Assert::AreEqual(3, count);

			ifstream gin(dstFile, ios::binary);
			double output[3] = { 0 };
			int readCount = 0;
			double val;
			while (gin.read((char*)&val, sizeof(val)) && readCount < 3)
				output[readCount++] = val;
			gin.close();

			Assert::AreEqual(3, readCount);
			Assert::AreEqual(-4.5, output[0], -9);
			Assert::AreEqual(-0.01, output[1], -9);
			Assert::AreEqual(-100.25, output[2], -9);

			remove(srcFile);
			remove(dstFile);
		}
