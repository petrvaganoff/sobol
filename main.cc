/* Binary loader 

Выводит общую информацию о бинарном файле

TODO:
1) Распечатка содержимого секции (подобно `readelf -x .shstrtab /bin/ls`)
2) Переопределение слабых символов
3) Распечатка символов данных

*/

#include <stdio.h>
#include <stdint.h>
#include <string>

#include "inc/loader.h"

int main(int argc, char *argv[])
{
	size_t i;

	Binary bin;
	Section *sec;
	Symbol *sym;

	std::string fname;
	std::string section_name;

	// обработка аргументов
	if (argc < 2) {
		printf("Usage: %s <path_to_binary> [ SECTION_NAME ]\n", argv[0]);
		return 1;
	}
 
	fname.assign(argv[1]); // перенос аргумента в переменную

	// загрузка бинаря
	if (load_binary(fname, &bin, Binary::BIN_TYPE_AUTO) < 0) {
		return 1;
	}

	// обработка второго параметра
	if (argc == 3) {
		bool find_section = false;
		section_name.assign(argv[2]);
		// TODO: Вывести справа char символы
		// перебор секций
		for(i = 0; i < bin.sections.size() && !find_section; i++) {
			sec = &bin.sections[i];
			// при совпадении с искомой секцией
			if (sec->name == section_name)
				find_section = true;
		}
		if (find_section) {
			uint64_t address_line = sec->vma;
			printf("\nHex dump of SECTION: '%s' (%s)\n  0x%016jx ", argv[2], 
				sec->type == Section::SEC_TYPE_CODE ? "CODE" : "DATA", address_line);
			// Вывод байтов секции
			for (int i = 0, j = 1, k = 1; i < sec->size; i++, j++, k++) {
				printf("%02x", *(sec->bytes + i));
				if (j % 4 == 0) {
					printf(" ");
					j = 0;
				}
				if (k % 16 == 0) {
					address_line += 0x10;
					printf("\n  0x%016jx ", address_line);
					k = 0;
				}
			}
			printf("\n\n");
			return 0;
		}
		else {
			printf("Not found section of '%s'!\n\n", argv[2]);
			return 1;
		}
	} else {  // вывод общей инфы о бинаре
		// путь | тип | архитектура | разрядность | точка входа
		printf("Loaded binary '%s' %s/%s (%u bits) Entrypoint@0x%016jx\n\n", 
					 bin.filename.c_str(), 
					 bin.type_str.c_str(), bin.arch_str.c_str(), 
					 bin.bits, bin.entry);

		// секции кода и данных
		// адрес | размер байт | имя секции | тип секции
		printf("SECTIONS:\n");
		for(i = 0; i < bin.sections.size(); i++) {
			sec = &bin.sections[i];
			printf("  0x%016jx %-8ju %-20s %s\n", 
						 sec->vma, sec->size, sec->name.c_str(), 
						 sec->type == Section::SEC_TYPE_CODE ? "CODE" : "DATA");
		}

		// символы
		if(bin.symbols.size() > 0) {
			printf("\nSYMBOLS:\n");
			for(i = 0; i < bin.symbols.size(); i++) {
				sym = &bin.symbols[i];
				printf("  %-40s 0x%016jx %s\n", 
							 sym->name.c_str(), sym->addr, 
							 (sym->type & Symbol::SYM_TYPE_FUNC) ? "FUNC" : "");
			}
		}
	}

	unload_binary(&bin);

	return 0;
}
