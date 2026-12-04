
#include "pch.h"
#include <fstream>
#include <string>
#include <cstdio>
#include "CppUnitTest.h"
#include "E:\Student\PR12.1  C++\PR12.1  C++\Funcs.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
				TEST_METHOD(TestProcessBin_MixedSymbols)
				{
					const char* inFile = "test_in_1.bin";
					const char* outFile = "test_out_1.bin";

					ofstream fout(inFile, ios::binary);
					const char input[] = { 'a', '5', 'b', 'c', '7', '8', 'k' };
					fout.write(input, sizeof(input));
					fout.close();

					ProcessBin(inFile, outFile);

					ifstream fin(outFile, ios::binary);
					string actual;
					char ch;
					while (fin.read(&ch, sizeof(ch))) {
						actual += ch;
					}
					fin.close();

					Assert::AreEqual(string("ac7"), actual);

					remove(inFile);
					remove(outFile);
				}

				TEST_METHOD(TestProcessBin_NoDigits)
				{
					const char* inFile = "test_in_2.bin";
					const char* outFile = "test_out_2.bin";

					ofstream fout(inFile, ios::binary);
					const char input[] = { 'a', 'b', 'c', 'd' };
					fout.write(input, sizeof(input));
					fout.close();

					ProcessBin(inFile, outFile);

					ifstream fin(outFile, ios::binary);
					string actual;
					char ch;
					while (fin.read(&ch, sizeof(ch))) {
						actual += ch;
					}
					fin.close();

					Assert::AreEqual(string(""), actual);

					remove(inFile);
					remove(outFile);
				}

				TEST_METHOD(TestProcessBin_ConsecutiveDigits)
				{
					const char* inFile = "test_in_3.bin";
					const char* outFile = "test_out_3.bin";

					ofstream fout(inFile, ios::binary);
					const char input[] = { '1', '2', '3' };
					fout.write(input, sizeof(input));
					fout.close();

					ProcessBin(inFile, outFile);

					ifstream fin(outFile, ios::binary);
					string actual;
					char ch;
					while (fin.read(&ch, sizeof(ch))) {
						actual += ch;
					}
					fin.close();

					Assert::AreEqual(string("12"), actual);

					remove(inFile);
					remove(outFile);
				}
			};
		}
