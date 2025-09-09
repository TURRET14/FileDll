#include <Windows.h>
#include <stdio.h>

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	
	HMODULE Dll = LoadLibraryA("FileDll.dll");
	if (!Dll)
	{
		printf("Ошибка!");
		return true;
	}

	BOOL (*ProcessFile)(CHAR* FileName);
	
	ProcessFile = (BOOL(*)(CHAR*))GetProcAddress(Dll, "ProcessFile");
	if (ProcessFile == NULL) {
		printf("Ошибка Загрузки Из Dll.");
		return true;
	}

	BOOL (*ProcessFileInMemory)(CHAR* FileName);



	ProcessFileInMemory = (BOOL(*)(CHAR*))GetProcAddress(Dll, "ProcessFileInMemory");
	if (ProcessFile == NULL) {
		printf("Ошибка Загрузки Из Dll.");
		return 1;
	}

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

	FreeLibrary(Dll);
	
	return false;
}