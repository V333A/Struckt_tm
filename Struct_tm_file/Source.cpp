#include <iostream>
#include "Header.h"

using namespace std;

void FreeDateArr(DateArr& arr)
{
	for (int i = 0; i < static_cast<int>(arr.size); i++)
	{
		delete arr.arr[i];
	}
	delete[] arr.arr;
	arr.arr = nullptr;
	arr.size = 0;
}

int main(int argc, char* argv[])
{
	if (argc < 2)
	{
		cout << "Use: Struct_tm_file.exe date.dat" << endl;
		return 1;
	}

	const char* filePath = argv[1];
	DateArr dateArrFromFile;
	ReadFromFile(filePath, dateArrFromFile);

	if (dateArrFromFile.arr == nullptr && dateArrFromFile.size == 0)
	{
		cout << "Can not open file: " << filePath << endl;
		return 1;
	}

	cout << "Array from file:" << endl;
	PrintDate(dateArrFromFile);

	tm searchDate;
	InitDate(searchDate, 2026, 2, 13);
	int index = FindFirst(dateArrFromFile, &searchDate);

	if (index != -1)
	{
		cout << "\nFound date by index: " << index << endl;
		DellByIndex(dateArrFromFile, nullptr, index);
		cout << "Date deleted." << endl;
	}
	else
	{
		cout << "\nDate not found." << endl;
	}

	Sort(dateArrFromFile);
	cout << "\nArray after delete and sort:" << endl;
	PrintDate(dateArrFromFile);

	SaveToFile(filePath, dateArrFromFile);
	FreeDateArr(dateArrFromFile);
	return 0;
}

/////////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!--
//// ДЗ   реалізувати фукції видалення і пошуку
///  запустити проект через cmd  передати в параметри назву файлу ("date.dat")  в файлі стартовий масив дат.
