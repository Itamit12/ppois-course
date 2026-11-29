# ППОИС — Лабораторные работы

Репозиторий с лабораторными работами по курсу «Проектирование программного обеспечения интеллектуальных систем».

## Структура

| Папка | Лабораторная | Статус |
|---|---|---|
| [lab1](./lab1) | Основы ООП: Vector3D + PostMachine | ✅ |
| [lab2](./lab2) | Крупный ООП-проект: авиакомпания (60 классов) | ✅ |
| [lab3](./lab3) | — | ⏳ |
| [lab4](./lab4) | — | ⏳ |

## Сборка и тесты (Windows)

### lab1

```powershell
cmake -S lab1 -B lab1/build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build lab1/build --config Debug --parallel
ctest --test-dir lab1/build -C Debug --output-on-failure
```

### lab2

```powershell
cmake -S lab2 -B lab2/build
cmake --build lab2/build --config Debug --parallel
ctest --test-dir lab2/build -C Debug --output-on-failure
.\lab2\build\Debug\lab2_cli.exe
```

Проверка количественных требований lab2 (классы, поля, поведения, исключения):

```powershell
python lab2/scripts/check_model.py
```

Подробное описание доменной модели, таблица классов, ассоциаций и исключений — в [lab2/README.md](./lab2/README.md).
