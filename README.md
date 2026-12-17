# LumaFlux

[Русский](#русский) | [English](#english)

## Русский

### О проекте

LumaFlux — интерактивная световая инсталляция,
реагирующая на окружающий звук в реальном времени.

Проект разработан для авторской стеклянной инсталляции
в интерьере отеля в Сочи.

Система преобразует музыку, человеческую речь
и окружающие звуки в динамические световые волны
с плавными градиентами, изменяемой яркостью
и усилением свечения при пересечении волн.

### Функциональность

- Независимое управление шестью адресными гирляндами.
- Анализ звукового сигнала с двух I2S-микрофонов.
- Нелинейная зависимость частоты рождения волн
  от амплитуды звука.
- Динамическое изменение яркости волн.
- Случайный одновременный запуск нескольких волн.
- Усиление яркости при пересечении волн.
- Настраиваемая длина и скорость движения волн.
- Собственная реализация кольцевого буфера.

### Аппаратная часть

- Микроконтроллер ESP32.
- 300 адресных светодиодов WS2812B.
- Два цифровых I2S-микрофона.
- Самодельная плата согласования логических уровней.
- Внешний источник питания 5 В.

### Стек технологий

- C++
- PlatformIO
- Arduino Framework
- FastLED 3.9.15

### Архитектура

Прошивка имеет модульную архитектуру с разделением
ответственности между обработкой звука, управлением
анимацией, рендерингом и аппаратным уровнем.

| Модуль | Назначение |
|---|---|
| MicrophoneController | Получение и обработка звукового сигнала |
| LightingController | Расчёт параметров анимации и запуск световых волн |
| WaveRenderer | Формирование профиля волн и накопление яркости |
| WaveBuffer | Хранение данных и управление кольцевым буфером |
| LedOutput | Подготовка цветовых данных для светодиодов |
| LedDriver | Аппаратное управление светодиодами через FastLED |

### Оптимизация

Для хранения и перемещения световых волн используется
собственная реализация кольцевого буфера.

Перемещение реализовано посредством изменения
логического индекса начала буфера без физического
копирования всех элементов при каждом сдвиге.

Для управления частотой рождения волн используется
нелинейная математическая зависимость от амплитуды
входного звукового сигнала.

Использование ресурсов первоначальной сборки:

- RAM — 8,5%
- Flash — 27,2%

### Статус проекта

Рабочая версия прошивки реализована, протестирована
и используется в реальной коммерческой инсталляции.

### Дальнейшее развитие

- Динамическая скорость движения волн
  в зависимости от амплитуды звука.
- Адаптивное затухание яркости.
- Дополнительная калибровка чувствительности
  микрофонов.

---

## English

### About

LumaFlux is an interactive lighting installation
that responds to ambient sound in real time.

The project was developed for a custom glass
installation in a hotel interior in Sochi, Russia.

The system transforms music, human speech and
ambient sounds into dynamic light waves with smooth
gradients, variable brightness and enhanced
illumination at wave intersections.

### Features

- Independent control of six addressable LED strings.
- Audio signal analysis using two I2S microphones.
- Nonlinear wave generation frequency based
  on sound amplitude.
- Dynamic wave brightness.
- Randomized simultaneous wave generation.
- Enhanced brightness at wave intersections.
- Configurable wave length and movement speed.
- Custom circular buffer implementation.

### Hardware

- ESP32 microcontroller.
- 300 WS2812B addressable LEDs.
- Two digital I2S microphones.
- Custom-built logic level shifting circuit.
- External 5V power supply.

### Technology Stack

- C++
- PlatformIO
- Arduino Framework
- FastLED 3.9.15

### Architecture

The firmware follows a modular architecture
with separation of responsibilities between
audio processing, animation control, rendering
and hardware-level operations.

| Module | Responsibility |
|---|---|
| MicrophoneController | Audio acquisition and processing |
| LightingController | Animation parameter calculation and wave generation |
| WaveRenderer | Wave profile generation and brightness accumulation |
| WaveBuffer | Circular buffer storage and management |
| LedOutput | LED color data preparation |
| LedDriver | Hardware-level LED control via FastLED |

### Optimization

A custom circular buffer implementation is used
to store and move light waves.

Wave movement is achieved by updating the logical
head index without physically copying all buffer
elements on every shift.

Wave generation frequency is controlled by a
nonlinear mathematical function of the input
audio amplitude.

Initial firmware resource usage:

- RAM — 8.5%
- Flash — 27.2%

### Project Status

A functional firmware version has been implemented,
tested and deployed in a real-world commercial
lighting installation.

### Future Improvements

- Audio-dependent wave movement speed.
- Adaptive brightness decay.
- Further microphone sensitivity calibration.