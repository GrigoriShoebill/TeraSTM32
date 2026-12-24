# TeraSTM32 — система контроля влажности

Курсовой проект: STM32F103 (BluePill) + OLED (SPI) + DHT22 + датчик воды + управление увлажнителем.

## Состав команды
| Роль | Участник | Задачи |
|---|---|---|
| Maintainer | @GrigoriShoebill | ревью, мерж, скелет, документация |
| Developer 1 | @Vika-Soloveva | OLED-драйвер, кнопка/EXTI, датчик воды |
| Developer 2 | @He4ayHo | DHT22 |

## Структура проекта
- Core/Inc, Core/Src — исходники
- MDK-ARM/ — проект Keil
- docs/ — схема, блок-схема, даташиты

## Документация
- [Схема подключений](docs/Схема.png)
- [Блок-схема логики](docs/логика.png)
- [Роли и задачи](docs/roles.md)

## Сборка
Открыть `MDK-ARM/test.uvprojx` в Keil uVision5 → Build.