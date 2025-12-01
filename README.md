# CoffeeMaker-RTOS

Симулятор кофемашины на STM32F401RE с использованием FreeRTOS.

## Описание

Проект реализует симулятор работы кофемашины с многоуровневой архитектурой на базе FreeRTOS. Система управляется через меню на LCD дисплее 16x2, подключенном по I2C, и эмулирует процесс приготовления кофе с помощью светодиодов.

## Основные компоненты

### Задачи FreeRTOS

- **ControllerTask** - ядро системы, конечный автомат управления процессом приготовления кофе
- **UserInputTask** - опрос кнопок с программным антидребезгом
- **DisplayTask** - вывод информации на LCD дисплей через I2C
- **ActuatorsTask** - управление светодиодами, эмулирующими актуаторы

### Периферия

- **LCD дисплей 16x2** (I2C) - отображение меню и статуса
- **3 кнопки**: ButtonUp, ButtonDown, ButtonSet - навигация и управление
- **3 светодиода**: Heating, Brewing, Ready - индикация состояния процесса

### Функциональность

- Выбор типа кофе: Cappuccino, Latte, Americano
- Настройка количества сахара: 0-5 кубиков
- Процесс приготовления:
  - Нагрев воды (10 секунд)
  - Заваривание кофе (10 секунд)
  - Готовность (10 секунд)
- Состояния: IDLE, MENU_COFFEE, MENU_SUGAR, HEATING, BREWING, READY, ERROR

## Система сборки

- **CMake** 3.22+
- **Toolchain**: GNU Arm Embedded Toolchain (arm-none-eabi-gcc)
- **Генерация**: .bin и .hex файлы автоматически создаются после сборки

## Сборка

```bash
cmake --preset Release
cmake --build build/Release
```

Или для Debug:

```bash
cmake --preset Debug
cmake --build build/Debug
```

## Структура проекта

- `Core/Src/` - исходный код приложения
- `Core/Inc/` - заголовочные файлы
- `Drivers/` - драйверы STM32 HAL
- `Middlewares/` - FreeRTOS
- `cmake/` - конфигурация CMake и toolchain

## Зависимости

- **liquidcrystal_i2c** - сторонняя библиотека для работы с LCD дисплеем HD44780 через I2C (файлы `Core/Src/liquidcrystal_i2c.c` и `Core/Inc/liquidcrystal_i2c.h`)

