#include <Windows.h>
#include <stdio.h>
#include "DllHeader.h"

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	printf("Введите Название Файла: ");
	CHAR FileName[256];
	scanf_s("%s", FileName, sizeof(FileName));
	printf("\nВведите Метод Обработки (0 - Обычный, 1 - Через Загрузку В Память): ");
	CHAR Type[2];
	scanf_s("%s", Type, sizeof(Type));
	if (Type[0] == '0') {
		if (ProcessFile(FileName)) {
			printf("Обработка Файла Успешно Выполнена!");
		}
		else {
			printf("При Обработке Файла Произошла Ошибка!");
		}
	}
	else {
		if (ProcessFileInMemory(FileName)) {
			printf("Обработка Файла Успешно Выполнена!");
		}
		else {
			printf("При Обработке Файла Произошла Ошибка!");
		}
	}
	return false;
}