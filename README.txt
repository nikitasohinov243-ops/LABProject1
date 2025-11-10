координата (0,0) находится в левом верхнем углу.

При наступании в яму в файл выводится GAME OVER и программа завершается.

# Компиляция всех файлов
gcc -o movdino lab.c field_and_dino.c Dino.c move.c obstacle.c check_and_format.c

# Запуск
./movdino input.txt output.txt

Структура проекта:
lab.c - главный исполняемый файл
field_and_dino.c - работа с полем и динозавром
move.c - движение и прыжки
obstacle.c - препятствия и объекты
check_and_format.c - проверки и файловые операции
Dino.c - структура динозавра
codeproc.h - заголовочный файл