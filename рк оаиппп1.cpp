#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>

// Функция для парсинга числа из строки
double parseNumber(const char* p) {
    double result = 0.0;
    double fraction = 0.0;
    double divisor = 1.0;
    bool decimalPoint = false;
    bool negative = false;

    // Пропускаем пробелы и знаки
    while (*p == ' ' || *p == '+' || *p == '-') {
        if (*p == '-') negative = true;
        p++;
    }

    // Читаем цифры
    while (*p) {
        if (*p >= '0' && *p <= '9') {
            if (!decimalPoint) {
                result = result * 10 + (*p - '0');
            }
            else {
                fraction = fraction * 10 + (*p - '0');
                divisor *= 10;
            }
        }
        else if (*p == '.') {
            decimalPoint = true;
        }
        else {
            break;
        }
        p++;
    }

    result += fraction / divisor;
    return negative ? -result : result;
}

// Функция для поиска подстроки и извлечения значения
double extractValue(const char* str, const char* pattern) {
    const char* p = str;

    // Ищем паттерн
    while (*p) {
        const char* temp = p;
        const char* pat = pattern;

        // Проверяем совпадение с паттерном
        while (*temp && *pat && *temp == *pat) {
            temp++;
            pat++;
        }

        // Если паттерн полностью совпал
        if (*pat == '\0') {
            // Пропускаем '=' и извлекаем число
            p = temp; // теперь p указывает на '='
            if (*p == '=') p++;
            return parseNumber(p);
        }
        p++;
    }
    return 0.0;
}

// Функция для извлечения времени из строки
std::string extractTime(const char* str) {
    const char* p = str;
    // Ищем "T="
    while (*p && !(*p == 'T' && *(p + 1) == '=')) p++;
    if (*p) {
        p += 2; // Пропускаем "T="
        // Извлекаем время (предполагаем формат 00:00:00)
        const char* start = p;
        while (*p && *p != ';') p++;
        return std::string(start, p - start);
    }
    return "";
}

int main() {
    setlocale(LC_ALL, "RU");

    // a) Вектор для хранения данных измерений
    std::vector<std::string> dataLogs = {
        "T=00:00:01;TEMP=134.6;PRESS=4.25;FLOW=1.23",
        "T=00:00:02;TEMP=135.1;PRESS=4.20;FLOW=1.22",
        "T=00:00:03;TEMP=136.8;PRESS=4.10;FLOW=1.18",
        "T=00:00:04;TEMP=139.2;PRESS=3.95;FLOW=1.10"
    };

    // c) Векторы для хранения данных
    std::vector<double> temp;
    std::vector<double> press;
    std::vector<double> flow;
    std::vector<std::string> times;

    std::cout << " АНАЛИЗ ДАННЫХ СЕНСОРОВ " << std::endl;

    // b) Обрабатываем каждую строку с помощью указателей
    for (const auto& log : dataLogs) {
        const char* p = log.c_str();

        // Извлекаем время
        times.push_back(extractTime(p));

        // Извлекаем значения датчиков
        double temperature = extractValue(p, "TEMP");
        double pressure = extractValue(p, "PRESS");
        double flowRate = extractValue(p, "FLOW");

        temp.push_back(temperature);
        press.push_back(pressure);
        flow.push_back(flowRate);

        std::cout << "Время: " << times.back()
            << " | TEMP: " << temperature
            << " | PRESS: " << pressure
            << " | FLOW: " << flowRate << std::endl;
    }

    // d) Рассчитываем статистику
    double sumTemp = 0, sumFlow = 0;
    double minPress = press[0];

    for (size_t i = 0; i < temp.size(); ++i) {
        sumTemp += temp[i];
        sumFlow += flow[i];
        if (press[i] < minPress) minPress = press[i];
    }

    double avgTemp = sumTemp / temp.size();
    double avgFlow = sumFlow / flow.size();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n СТАТИСТИКА " << std::endl;
    std::cout << "Средняя температура: " << avgTemp << " °C" << std::endl;
    std::cout << "Минимальное давление: " << minPress << " атм" << std::endl;
    std::cout << "Средний расход: " << avgFlow << " м³/с" << std::endl;

    // e) Проверка аварийных ситуаций
    std::cout << "\n ПРОВЕРКА АВАРИЙНЫХ СИТУАЦИЙ " << std::endl;

    for (size_t i = 1; i < temp.size(); ++i) {
        double deltaTemp = temp[i] - temp[i - 1];
        double deltaPress = press[i] - press[i - 1];

        if (deltaTemp > 2.0) {
            std::cout << "Warning: rapid temperature rise at "
                << times[i - 1] << "-" << times[i]
                << ": +" << deltaTemp << " °C" << std::endl;
        }

        if (deltaPress < -0.3) {
            std::cout << "Warning: pressure drop at "
                << times[i - 1] << "-" << times[i]
                << ": " << deltaPress << " атм" << std::endl;
        }
    }

    // f) Вычисление скорости изменений (производных)
    std::vector<double> dTemp;
    std::vector<double> dPress;

    for (size_t i = 1; i < temp.size(); ++i) {
        dTemp.push_back(temp[i] - temp[i - 1]); // °C/сек
        dPress.push_back(press[i] - press[i - 1]); // атм/сек
    }

    // g) Поиск максимальных изменений
    double maxDTemp = dTemp[0];
    double maxDPress = dPress[0];
    size_t maxTempIndex = 0;
    size_t maxPressIndex = 0;

    for (size_t i = 0; i < dTemp.size(); ++i) {
        if (std::abs(dTemp[i]) > std::abs(maxDTemp)) {
            maxDTemp = dTemp[i];
            maxTempIndex = i;
        }
        if (std::abs(dPress[i]) > std::abs(maxDPress)) {
            maxDPress = dPress[i];
            maxPressIndex = i;
        }
    }

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\n МАКСИМАЛЬНЫЕ ИЗМЕНЕНИЯ " << std::endl;
    std::cout << "Max dT/dt at T=" << times[maxTempIndex + 1]
        << ": " << std::showpos << maxDTemp << " °C/s" << std::endl;
    std::cout << "Max dP/dt at T=" << times[maxPressIndex + 1]
        << ": " << maxDPress << " атм/s" << std::endl;

    // Дополнительная информация о трендах
    std::cout << "\n АНАЛИЗ ТРЕНДОВ " << std::endl;
    double totalTempChange = temp.back() - temp.front();
    double totalPressChange = press.back() - press.front();

    std::cout << "Общее изменение температуры: " << std::showpos
        << totalTempChange << " °C" << std::endl;
    std::cout << "Общее изменение давления: " << totalPressChange << " атм" << std::endl;

    if (totalTempChange > 0) {
        std::cout << "Температура повышается" << std::endl;
    }
    else {
        std::cout << "Температура понижается" << std::endl;
    }

    if (totalPressChange > 0) {
        std::cout << "Давление повышается" << std::endl;
    }
    else {
        std::cout << "Давление понижается" << std::endl;
    }

    return 0;
}