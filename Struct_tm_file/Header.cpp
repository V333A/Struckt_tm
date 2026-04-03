#include "Header.h"
#include <iomanip>

void InitDate(tm& date, int y, int m, int d)
{
	date = {};
	date.tm_year = y - 1900;
	date.tm_mon = m - 1;
	date.tm_mday = d;
}

void PrintDate(const tm& date)
{
	cout << setw(4) << date.tm_year + 1900 << "/ " << setw(2) << date.tm_mon + 1 << "/ " << date.tm_mday << endl;
}

void PrintDate(const DateArr& arrDate)
{
	for (int i = 0; i < static_cast<int>(arrDate.size); i++)
	{
		PrintDate(*(arrDate.arr[i]));
	}
}

void InsertByIndex(DateArr& arrDate, tm* newDate, int index)
{
	int size = static_cast<int>(arrDate.size);
	if (index < 0 || index > size)
	{
		return;
	}

	tm** temp = new tm * [size + 1];
	for (int i = 0; i < index; i++)
	{
		temp[i] = arrDate.arr[i];
	}

	temp[index] = newDate;

	for (int i = index; i < size; i++)
	{
		temp[i + 1] = arrDate.arr[i];
	}

	delete[] arrDate.arr;
	arrDate.arr = temp;
	arrDate.size++;
}

void AddLast(DateArr& arrDate, tm* newDate)
{
	InsertByIndex(arrDate, newDate, static_cast<int>(arrDate.size));
}

void DellByIndex(DateArr& arrDate, tm* /*newDate*/, int index)
{
	int size = static_cast<int>(arrDate.size);
	if (index < 0 || index >= size || arrDate.arr == nullptr)
	{
		return;
	}

	delete arrDate.arr[index];

	if (size == 1)
	{
		delete[] arrDate.arr;
		arrDate.arr = nullptr;
		arrDate.size = 0;
		return;
	}

	tm** temp = new tm * [size - 1];
	for (int i = 0; i < index; i++)
	{
		temp[i] = arrDate.arr[i];
	}
	for (int i = index + 1; i < size; i++)
	{
		temp[i - 1] = arrDate.arr[i];
	}

	delete[] arrDate.arr;
	arrDate.arr = temp;
	arrDate.size--;
}

int FindFirst(DateArr& arrDate, tm* date)
{
	for (int i = 0; i < static_cast<int>(arrDate.size); i++)
	{
		if (!CompareDate(arrDate.arr[i], date) && !CompareDate(date, arrDate.arr[i]))
		{
			return i;
		}
	}
	return -1;
}

bool CompareDate(tm* date1, tm* date2)
{
	tm copy1 = *date1;
	tm copy2 = *date2;
	time_t t1 = mktime(&copy1);
	time_t t2 = mktime(&copy2);
	return t1 > t2;
}

void Sort(DateArr& arrDate)
{
	int size = static_cast<int>(arrDate.size);
	for (int n = 1; n < size; n++)
	{
		for (int i = 0; i < size - n; i++)
		{
			if (CompareDate(arrDate.arr[i], arrDate.arr[i + 1]))
			{
				swap(arrDate.arr[i], arrDate.arr[i + 1]);
			}
		}
	}
}

void SaveToFile(const char* filePath, const DateArr& arrDate)
{
	FILE* f = nullptr;
	fopen_s(&f, filePath, "wb");
	if (!f) return;

	int size = static_cast<int>(arrDate.size);
	fwrite(&size, sizeof(int), 1, f);
	for (int i = 0; i < size; i++)
	{
		fwrite(arrDate.arr[i], sizeof(tm), 1, f);
	}

	fclose(f);
}

void ReadFromFile(const char* filePath, DateArr& arrDate)
{
	FILE* f = nullptr;
	fopen_s(&f, filePath, "rb");
	if (!f) return;

	for (int i = 0; i < static_cast<int>(arrDate.size); i++)
	{
		delete arrDate.arr[i];
	}
	delete[] arrDate.arr;
	arrDate.arr = nullptr;
	arrDate.size = 0;

	int size = 0;
	fread(&size, sizeof(int), 1, f);
	arrDate.size = size;
	arrDate.arr = new tm * [arrDate.size];

	for (int i = 0; i < size; i++)
	{
		arrDate.arr[i] = new tm;
		fread(arrDate.arr[i], sizeof(tm), 1, f);
	}

	fclose(f);
}
