# Snake

### EN

The following components are required to assemble the playing field:

|Component|Purpose|
|:-|:-|
|Arduino UNO|Main plate|
|Breadboard|Connection board|
|Analog joystick|Control of Snake, pause|
|Button 4PIN|Restart game|
|Buzzer (Passive)|Sounds|
|2.8`` TFT 320xRGBx240|Display for image|
---
#### Connection diagrams for each component

- 2.8`` TFT 320xRGBx240

|Display pin|Arduino UNO pin|Purpose|
|:-|:-|:-|
|VCC|5V|Power|
|GND|GND|Ground|
|CS|D10|Device selection on the SPI-bus|
|RESET|D8|Resetting the display controller|
|DC|D9|Data or command|
|SDI|D11|Data from Arduino to the display|
|SCK|D13|SPI clock signal|
|SDO|D12|Data from the display|
|LED|3.3V|Screen backlight|
|T_CS|3.3V|Disables the touch controller|

- Analog joystick

|Joystick pin|Arduino UNO pin|Purpose|
|:-|:-|:-|
|VCC|5V|Power|
|GND|GND|Ground|
|VRX|A0|Axis X|
|VRY|A1|Axis Y|
|SW|D2|Button|

- Button 4PIN

|Button contact|Arduino UNO pin|
|:-|:-|
|Leg 1 (Diagonal)|D5|
|Leg 4 (Diagonal)|GND|

- Passive buzzer

|Buzzer pin|Arduino UNO pin|
|:-|:-|
|Long leg (+)|D4|
|Short leg (-)|GND|

### RU

Для сборки макета для игры необходимы следующие компоненты:

|Компонент|Назначение|
|:-|:-|
|Arduino UNO|Основная плата|
|Макетная плата|Плата для соединений|
|Аналоговый джойстик|Управление змейкой, пауза|
|Кнопка 4PIN|Рестарт игры|
|Зуммер (Пассивный)|Звуки|
|2.8`` TFT 320xRGBx240|Дисплей для изображения|
---
#### Схемы подключения для каждого компонента

- 2.8`` TFT 320xRGBx240

|Пин дисплея|Пин Arduino UNO|Назначение|
|:-|:-|:-|
|VCC|5V|Питание|
|GND|GND|Общая земля|
|CS|D10|Выбор устройства на SPI-шине|
|RESET|D8|Сброс контроллера дисплея|
|DC|D9|Данные или команда|
|SDI|D11|Данные от Arduino к дисплею|
|SCK|D13|Тактовый сигнал SPI|
|SDO|D12|Данные от дисплея|
|LED|3.3V|Подсветка экрана|
|T_CS|3.3V|Отключает тач-контроллер|

- Аналоговый джойстик

|Пин джойстика|Пин Arduino UNO|Назначение|
|:-|:-|:-|
|VCC|5V|Питание|
|GND|GND|Общая земля|
|VRX|A0|Ось X|
|VRY|A1|Ось Y|
|SW|D2|Кнопка нажатия|

- Кнопка 4PIN

|Контакт кнопки|Пин Arduino UNO|
|:-|:-|
|Ножка 1 (Диагональ)|D5|
|Ножка 4 (Диагональ)|GND|

- Пассивный зумер

|Пин зумера|Пин Arduino UNO|
|:-|:-|
|Длинная ножка (+)|D4|
|Короткая ножка (-)|GND|
