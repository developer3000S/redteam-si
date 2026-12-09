# 🛡️ RED TEAM PLATFORM - C Implementation

**Единый контроллер автономного пентестинга, разведки и управления уязвимостями для Linux, macOS, Windows**

[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20Windows-blue)]()
[![Language](https://img.shields.io/badge/Language-C11-orange)]()

![Platforms](https://img.shields.io/badge/Build-Experimental-yellow)
![Version](https://img.shields.io/badge/Version-1.0.0-purple)

## 📋 Обзор

`redteam-si` — это переписанная на языке C версия RED TEAM PLATFORM. Обеспечивает кроссплатформенную поддержку Linux, macOS и Windows, предлагая производительность на уровне нативных приложений и возможность компиляции в единый бинарный файл.

Проект сохраняет полную функциональность оригинальной Python-версии, но предлагает:
- **Производительность**: Более быстрый запуск и меньше потребление памяти
- **Кроссплатформенность**: Единая сборка для Linux, macOS, Windows
- **Совместимость**: Полная поддержка всех инструментов (через обертки subprocess)
- **Без зависимостей Python**: уменьшается поверхность атак и упрощается развёртывание

## 🎯 Краткий обзор

`redteam-si` — это консолидированная платформа класса Red Team, объединяющая более 10 профессиональных проектов информационной безопасности в единый, легко развертываемый инструмент для авторизованного тестирования на проникновение, сбора разведданных, автоматизации атак и управления уязвимостями.

## 📁 Структура проекта

```
redteam-si/
├── CMakeLists.txt         # CMake конфигурация
├── Makefile              #辅助ный Makefile
├── README.md             # Документация
├── LICENSE               # MIT License
├── ToDo.md               # План разработки
├── src/
│   ├── main.c            # Точка входа
│   ├── cli.c/h           # CLI интерфейс
│   ├── config.c/h        # Управление конфигурацией
│   ├── utils.c/h         # Утилиты
│   ├── platform.c/h      # Платформозависимый код
│   ├── network.c/h       # Сетевые функции
│   ├── linux/            # Linux специфичный код
│   ├── win/              # Windows специфичный код
│   └── macos/            # macOS специфичный код
└── resources/
    ├── conf/             # Конфигурационные файлы
    └── templates/        # Шаблоны отчетов
```

## 🚀 Возможности

### 🔥 Основная функциональность

- **Единый CLI** - Интерфейс `redteam` для управления всеми модулями
- **Кроссплатформенность** - Linux (x86_64, ARM64), macOS (Intel, Apple Silicon), Windows (x86_64)
- **Офенсивные инструменты** - Обертки для 269+ CLI-инструментов Kali Linux
- **Разведка и OSINT** - OpenOSINT, Reize, Nmap, Masscan
- **Управление уязвимостями** - VulnPilot, ArgusWatch
- **Контроль egress** - DNS-белые списки
- **Этика и авторизация** - Политики in-scope/out-of-scope

### 🔧 Технические возможности

- **Популярные инструменты**: Nmap, Wireshark, Metasploit, Burp Suite, SQLMap, John, Hydra, Aircrack-ng
- **Интеграции**: Curl для HTTP, OpenSSL для шифрования
- **Форматы отчетов**: PDF, HTML, Markdown, JSON
- **Привязка к MITRE ATT&CK**: 706 техник автоматически
- **Режим низкой ресурсоемкости**: Оптимизация под Raspberry Pi

## 🛠️ Установка

### Требование

- **CMake** >= 3.16
- **gcc/clang** версии C11
- **libyaml-dev** / **libyaml-devel** (для чтения YAML)
- **libjson-c-dev** / **json-c-devel** (для JSON парсинга)
- **libcurl4-openssl-dev** / **libcurl-devel** (опционально)
- **pkg-config**

### Linux (Ubuntu/Debian)

```bash
# Установка зависимостей
sudo apt-get update
sudo apt-get install -y cmake gcc libyaml-dev libjson-c-dev libcurl4-openssl-dev pkg-config

# Клонируйте репозиторий
git clone https://github.com/yourorg/redteam-si.git
cd redteam-si

# Сборка
mkdir build && cd build
cmake ..
make

# Установка
sudo make install
```

### macOS (Homebrew)

```bash
# Установка зависимостей
brew install cmake pkg-config libyaml json-c libcurl

# Сборка
mkdir build && cd build
cmake ..
make
```

### Windows (MinGW)

```bash
# Установка (через MSYS2/Chocolatey)
choco install cmake mingw
# установите libyaml, json-c вручную из vcpkg

# Сборка
mkdir build && cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

### Docker (быстрая сборка)

```bash
docker build -t redteam-si .
```

## 💡 Использование

### Базовые команды

```bash
# Показать статус системы
redteam status

# Запустить разведку
redteam recon --target 192.168.1.0/24 --mode fast

# Запустить атаку (C2 агент)
redteam attack --target example.com --profile aggressive

# Запустить автономного пентестера
redteam agent run strix --scope in --priority high

# Запустить сканирование уязвимостей
redteam vuln --scanner vulnpilot --target 10.0.0.0/8

# Сгенерировать отчет
redteam report --format pdf --include-mitre

# Очистка
redteam clean --temp --evidence
```

### Конфигурация

```bash
# Изменить конфигурацию
redteam config --edit

# Или вручную
cp config/config.yaml.example ~/.redteam/config/
nano ~/.redteam/config/config.yaml
```

#### Пример конфигурации

```yaml
profiles:
  arm_mini:  # Для Raspberry Pi (основной)
    resource_usage: low
    parallel_threads: 2
  
  arm_full:  # Расширенный
    resource_usage: high
    parallel_threads: 4

network_scope:
  target_networks:
    - "192.168.1.0/24"
    - "10.0.0.0/8"
  
  exclude_subnets:
    - "192.168.1.100/32"  # Запрет на атаку отдельных адресов

egress_control:
  enabled: true
  egress_guard_mode: "strict"
  dns_lookup:
    - "*.in-scope.local"
    - "updates.kali.org"
```

## 📚 Модули платформы

| Модуль | Описание | Инструменты |
|--------|----------|-------------|
| **RECON** | Сбор информации и OSINT | OpenOSINT (19 инструментов), Reize, Nmap |
| **OFFENSIVE** | Ofensивные инструменты | Metasploit, SQLMap, Hydra, Burp Suite |
| **POST-EXPLOITATION** | Следы и криминалистика | Агенты Aegis |
| **AI AGENTS** | Автономные ИИ-агенты | Strix, Aegis, CAI, ClawFast |
| **CLI** | Единый CLI интерфейс | redteam |
| **VULN-MANAGMENT** | Управление уязвимостями | VulnPilot, ArgusWatch |
| **INTEL** | Разведка угроз | CSV CVE database |
| **INFRA** | Инфраструктура | ARTEX, egress-guard, sandbox |
| **AGENT-TOOLS** | Автономный код-агент | ZimZilla |

## 🔒 Безопасность и этика

### Границы действия (Scope)

```yaml
# config/config.yaml
network_scope:
  exclude_subnets:
    - "*.bank*"
    - "*.911*"
    - "*government*"
  # Запрещенные инструменты
  forbidden_tools:
    - "ddos_attack"
    - "phishing_template"
    - "payload_remotely_download"
```

### Контроль исходящего трафика (Egress)

```yaml
egress_control:
  enabled: true
  dns_lookup:
    - "*.in-scope.local"
    - "updates.kali.org"
    - "*.github.com"
  egress_guard_mode: "strict"
```

### Архитектура доказательств

Каждая операция автоматически сохраняет:
- Логи действий
- Экраны
- Конфигурацию сессии
- Выводы инструментов
- Привязку к MITRE ATT&CK техникам

## 📈 Проекты разработки

- [ ] **S1**: Завершение базовой CLI архитектуры
- [ ] **S2**: Прототип интеграции с Nmap/SQLMap
- [ ] **S3**: Кроссплатформенная сборка
- [ ] **S4**: Юнит-тесты
- [ ] **S5**: Полная документация

## 🤝 Вклад в проект

Проект открыт для контрибуций. Пожалуйста, пройдите:

1. `Fork` репозитория
2. `git clone <fork_url>`
3. `git checkout -b feature-branch`
4. `git add .`
5. `git commit -m "Description"`
6. `git push origin feature-branch`
7. Создайте Pull Request

## 📄 Лицензия

Данный проект распространяется под лицензией **MIT**. Смотрите файл `LICENSE` для деталей.

## 📞 Контакты

- **GitHub**: [https://github.com/developer3000S/redteam-si](https://github.com/developer3000S/redteam-si)
- **Discord**: Канал `#redteam-platform`
- **Email**: developer3000@mail.ru

## 🏷️ Ключевые слова

`redteam` `пентест` `безопасность` `кибербезопасность` `autonomous` `ai` `raspberry` `kali` `arm64` `offensive` `recon` `osint` `vulnerability` `mitre` `attack` `c2` `cncs` `agent` `automation` `security` `ethics` `compliance` `approval` `scope` `out_of_scope` `egress` `stealth` `stealthy` `cover_x` `trail` `receipts`

---

© 2025 Red Team Platform. Все права защищены. Разработано с соблюдением этических принципов информационной безопасности.

[Вернуться к содержимому](#-red-team-platform---c-implementat-158591)
