# Лабораторная работа №2. Крупный ООП-проект

**Домен:** авиакомпания (пассажирские и грузовые перевозки, флот, экипажи, продажи билетов, обслуживание и управление).

Проект реализован на C++17 в виде библиотеки `lab2_lib`, демонстрационного CLI `lab2_cli` и набора unit-тестов на GoogleTest. Каждый класс описан в отдельном заголовке `include/airline/<Module>/<Class>.h` и реализован в `src/<Module>/<Class>.cpp`; `include/airline/Airline.h` остаётся umbrella-заголовком, который подключает все классы. Иерархия исключений — в `include/airline/Exceptions.h`, общие forward-объявления — в `include/airline/Fwd.h`.

## Выполнение количественных требований

| Показатель | Требование | Фактически |
|---|---|---|
| Классы предметной области | ≥ 50 | **60** |
| Поля (суммарно по всем классам) | ≥ 150 | **238** |
| Уникальные поведения | ≥ 100 | **270** |
| Ассоциации между классами | ≥ 30 | **105** |
| Собственные классы исключений | ≥ 12 | **18** |

Методика подсчёта:

- **Поля** — все объявленные поля классов (включая `private` и `protected`), без учёта унаследованных полей базовых классов.
- **Поведения** — публичные методы с доменной логикой. Конструкторы, деструкторы, геттеры (`get*`), сеттеры (`set*`) и операторы не учитываются. Методы-предикаты (`is*`, `can*`, `has*`) учитываются, если реализуют правило предметной области, а не просто возвращают поле.
- **Ассоциации** — случаи, когда класс входит в другой класс как поле, параметр метода или элемент контейнера. Наследование (`Employee → Person`) также считается ассоциацией.
- Проверить классы, поля, поведения и исключения можно скриптом:

```bash
python lab2/scripts/check_model.py
```

Ожидаемый вывод:

```text
classes:      60 (min 50)
fields:       238 (min 150)
behaviours:   270 (min 100)
exceptions:   18 (min 12)
result:       OK
```

## Структура проекта

```text
lab2/
├── CMakeLists.txt
├── README.md
├── include/airline/
│   ├── Airline.h          # umbrella-заголовок: подключает все классы
│   ├── Fwd.h              # forward-объявления 60 классов
│   ├── Exceptions.h       # 18 классов исключений
│   ├── Common/            # 7 заголовков: Date.h, Address.h, ..., Person.h
│   ├── People/            # 8 заголовков: Employee.h, Pilot.h, ..., CrewAssignment.h
│   ├── Fleet/             # 8 заголовков: AircraftType.h, ..., Hangar.h
│   ├── Operations/        # 10 заголовков: Airport.h, ..., NavigationSystem.h
│   ├── Commerce/          # 11 заголовков: Seat.h, ..., LoyaltyAccount.h
│   ├── Services/          # 6 заголовков: Baggage.h, ..., CustomerFeedback.h
│   └── Management/        # 10 заголовков: Department.h, ..., AirlineCompany.h
├── src/
│   ├── Common/            # Date.cpp, Address.cpp, ... + Internal.h
│   ├── People/            # Employee.cpp, Pilot.cpp, ... + Internal.h
│   ├── Fleet/             # AircraftType.cpp, ... + Internal.h
│   ├── Operations/        # Airport.cpp, Flight.cpp, ... + Internal.h
│   ├── Commerce/          # Seat.cpp, Ticket.cpp, ... + Internal.h
│   ├── Services/          # Baggage.cpp, Cargo.cpp, ... + Internal.h
│   ├── Management/        # Department.cpp, AirlineCompany.cpp, ... + Internal.h
│   └── demo.cpp           # сквозной демонстрационный сценарий
├── tests/
│   ├── test_airline.cpp      # 18 сквозных тестов домена
│   ├── test_common.cpp       # Date, Address, ContactInfo, Passport, Visa, Money, Person
│   ├── test_people.cpp       # сотрудники, пассажиры, экипажи
│   ├── test_fleet.cpp        # флот, топливо, двигатели, ангар
│   ├── test_operations.cpp   # аэропорты, рейсы, расписание, погода, навигация
│   ├── test_commerce.cpp     # места, билеты, брони, оплата, лояльность
│   ├── test_services.cpp     # багаж, груз, питание, стойки, отзывы
│   └── test_management.cpp   # департаменты, ТО, отчёты, компания
└── scripts/
    └── check_model.py        # проверка количественных требований
```

## Сборка, запуск и тесты

Требования: компилятор с поддержкой C++17 и CMake 3.15+. GoogleTest скачивается автоматически через `FetchContent` при первой конфигурации, поэтому нужен доступ в интернет. Если сети нет, тесты можно отключить флагом `-DLAB2_BUILD_TESTS=OFF`.

### Windows (Ninja, рекомендуется)

Все команды выполняйте в **Developer Command Prompt for VS 2022** (или в PowerShell после запуска `vcvars64.bat`), иначе CMake не найдёт `cl.exe`.

```powershell
cmake -S lab2 -B lab2/build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build lab2/build
ctest --test-dir lab2/build --output-on-failure
.\lab2\build\lab2_cli.exe
```

### Windows (NMake, без Ninja)

В Developer Command Prompt генератором по умолчанию является NMake Makefiles, поэтому `-G` можно не указывать:

```powershell
cmake -S lab2 -B lab2/build-nmake
cmake --build lab2/build-nmake --parallel
ctest --test-dir lab2/build-nmake --output-on-failure
.\lab2\build-nmake\lab2_cli.exe
```

### Linux / macOS

```bash
cmake -S lab2 -B lab2/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab2/build --parallel
ctest --test-dir lab2/build --output-on-failure
./lab2/build/lab2_cli
```

## Сводная таблица классов

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Address | 6 | 4 | — |
| Aircraft | 6 | 9 | AircraftType, FuelTank, Engine, Flight |
| AircraftType | 5 | 4 | — |
| AirlineCompany | 7 | 8 | Aircraft, Employee, FlightRoute, Hub, FlightSchedule, Flight, Money |
| Airliner | 2 | 5 | Aircraft |
| Airport | 5 | 4 | Address |
| Baggage | 5 | 4 | Passenger, Money |
| BoardingPass | 4 | 4 | Ticket, Gate |
| Booking | 4 | 5 | Passenger, Ticket, Date, Money |
| Cargo | 5 | 4 | Money |
| CargoPlane | 3 | 5 | Aircraft |
| CateringOrder | 3 | 5 | Flight, Meal, Money |
| CheckInDesk | 4 | 6 | Terminal |
| ContactInfo | 3 | 4 | — |
| Crew | 3 | 5 | Employee, Pilot |
| CrewAssignment | 5 | 3 | Crew, Flight, Date |
| CrewRoster | 2 | 4 | CrewAssignment, Crew, Flight |
| CustomerFeedback | 3 | 3 | Passenger |
| Date | 3 | 7 | — |
| Department | 3 | 4 | Employee |
| Dispatcher | 2 | 4 | Employee, Flight, Crew, IncidentReport |
| EmergencyProcedure | 3 | 3 | — |
| Employee | 5 | 5 | Person, Date |
| Engine | 4 | 4 | — |
| Fare | 5 | 4 | Flight, Money |
| Flight | 11 | 8 | FlightRoute, Aircraft, Passenger, Date |
| FlightAttendant | 3 | 4 | Employee |
| FlightLog | 3 | 5 | Flight |
| FlightPlan | 5 | 5 | Flight, FlightRoute |
| FlightRoute | 4 | 4 | Airport |
| FlightSchedule | 2 | 5 | Flight, Date |
| FuelTank | 2 | 4 | — |
| Gate | 4 | 5 | Terminal, Flight |
| Hangar | 3 | 4 | Aircraft |
| Hub | 3 | 3 | Airport |
| IncidentReport | 4 | 4 | Flight |
| Invoice | 4 | 4 | Payment, Money |
| LoyaltyAccount | 4 | 4 | Passenger, Date |
| LoyaltyProgram | 3 | 4 | Money |
| MaintenanceRecord | 6 | 5 | Aircraft, Mechanic, Date, Money |
| MaintenanceSchedule | 3 | 3 | Aircraft, Date |
| Meal | 4 | 3 | Money |
| Mechanic | 2 | 3 | Employee, AircraftType, Aircraft |
| Money | 2 | 5 | — |
| NavigationSystem | 3 | 3 | Date |
| Passenger | 3 | 6 | Person, LoyaltyAccount, Ticket, Date |
| Passport | 5 | 3 | Date |
| Payment | 6 | 4 | Money, Date |
| Person | 5 | 5 | Passport, ContactInfo, Date |
| Pilot | 4 | 6 | Employee, AircraftType |
| PricingEngine | 3 | 3 | Flight, Fare, Money |
| PrivateJet | 2 | 4 | Aircraft, Passenger |
| RefundPolicy | 3 | 4 | Ticket, Money |
| RevenueReport | 3 | 4 | Money |
| Runway | 5 | 5 | Aircraft |
| Seat | 6 | 6 | — |
| Terminal | 3 | 4 | Gate |
| Ticket | 6 | 7 | Passenger, Flight, Seat, Money |
| Visa | 4 | 3 | Date |
| WeatherReport | 5 | 4 | Date |

## Подробное описание классов

### Common — базовые value-объекты (7 классов)

**Date** — календарная дата.
- Поля: `day_`, `month_`, `year_`.
- Методы: `isValid`, `toString`, `addDays`, `daysBetween`, `isBefore`, `isSameDay`, `isWeekend`.
- Ассоциации: —.

**Address** — почтовый адрес с координатами.
- Поля: `street_`, `city_`, `country_`, `postalCode_`, `latitude_`, `longitude_`.
- Методы: `format`, `distanceTo`, `isValid`, `isSameCountry`.
- Ассоциации: —.

**ContactInfo** — контакты человека.
- Поля: `phone_`, `email_`, `emergencyPhone_`.
- Методы: `isValidEmail`, `maskedPhone`, `updateEmail`, `updatePhone`.
- Ассоциации: —.

**Passport** — загранпаспорт.
- Поля: `number_`, `issuedBy_`, `issueDate_`, `expiryDate_`, `nationality_`.
- Методы: `isValidOn`, `isExpired`, `maskedNumber`.
- Ассоциации: `Date`.

**Visa** — виза в страну.
- Поля: `country_`, `number_`, `validFrom_`, `validUntil_`.
- Методы: `isValidFor`, `extend`, `isExpired`.
- Ассоциации: `Date`.

**Money** — денежная сумма в валюте.
- Поля: `amount_`, `currency_`.
- Методы: `add`, `subtract`, `convertTo`, `isPositive`, `format`.
- Ассоциации: —.

**Person** — базовый класс человека.
- Поля: `firstName_`, `lastName_`, `birthDate_`, `passport_`, `contact_`.
- Методы: `fullName`, `age`, `isAdult`, `updateContact`, `hasValidPassport`.
- Ассоциации: `Passport`, `ContactInfo`, `Date`.

### People — люди, сотрудники и экипажи (8 классов)

**Employee** — сотрудник авиакомпании.
- Поля: `employeeId_`, `hireDate_`, `salary_`, `department_`, `status_`.
- Методы: `promote`, `calculateBonus`, `terminate`, `isActive`, `yearsOfService`.
- Ассоциации: `Person` (наследование), `Date`.

**Pilot** — пилот.
- Поля: `licenseNumber_`, `flightHours_`, `rank_`, `typeRatings_`.
- Методы: `canFly`, `addTypeRating`, `addFlightHours`, `upgradeRank`, `isCaptain`, `renewLicense`.
- Ассоциации: `Employee` (наследование), `AircraftType`.

**FlightAttendant** — бортпроводник.
- Поля: `languages_`, `rank_`, `certifications_`.
- Методы: `addLanguage`, `canSpeak`, `assignToCabin`, `isSenior`.
- Ассоциации: `Employee` (наследование).

**Mechanic** — авиатехник.
- Поля: `specialization_`, `certificates_`.
- Методы: `certify`, `canService`, `inspect`.
- Ассоциации: `Employee` (наследование), `AircraftType`, `Aircraft`.

**Dispatcher** — диспетчер.
- Поля: `shift_`, `radioCallsign_`.
- Методы: `assignFlight`, `releaseFlight`, `handleEmergency`, `isOnShift`.
- Ассоциации: `Employee` (наследование), `Flight`, `Crew`, `IncidentReport`.

**Passenger** — пассажир.
- Поля: `loyaltyAccount_`, `preferences_`, `baggageAllowance_`.
- Методы: `addMiles`, `redeemMiles`, `upgradeClass`, `hasValidDocuments`, `requestSpecialAssistance`, `linkLoyaltyAccount`.
- Ассоциации: `Person` (наследование), `LoyaltyAccount`, `Ticket`, `Date`.

**Crew** — экипаж рейса.
- Поля: `members_`, `captain_`, `minSize_`.
- Методы: `addMember`, `removeMember`, `isComplete`, `totalFlightHours`, `findMember`; дополнительно `setCaptain`.
- Ассоциации: `Employee`, `Pilot`.

**CrewAssignment** — назначение экипажа на рейс.
- Поля: `crew_`, `flight_`, `role_`, `assignedAt_`, `active_`.
- Методы: `confirm`, `release`, `isActive`.
- Ассоциации: `Crew`, `Flight`, `Date`.

### Fleet — флот (8 классов)

**AircraftType** — технические характеристики типа ВС.
- Поля: `manufacturer_`, `model_`, `seatCapacity_`, `maxRange_`, `fuelBurnPerKm_`.
- Методы: `canReach`, `estimateFuel`, `isWideBody`, `validate`.
- Ассоциации: —.

**FuelTank** — топливный бак.
- Поля: `capacity_`, `level_`.
- Методы: `refuel`, `consume`, `isLow`, `percentage`.
- Ассоциации: —.

**Engine** — двигатель.
- Поля: `serial_`, `thrust_`, `hours_`, `status_`.
- Методы: `start`, `shutdown`, `needsOverhaul`, `addHours`.
- Ассоциации: —.

**Aircraft** — абстрактное воздушное судно.
- Поля: `registration_`, `type_`, `year_`, `status_`, `fuelTank_`, `engines_`.
- Методы: `isAvailable`, `calculateFuel`, `assignToFlight`, `sendToMaintenance`, `age`, `currentRange`, `addEngine`, `totalThrust`, `category` (чисто виртуальный).
- Ассоциации: `AircraftType`, `FuelTank`, `Engine`, `Flight`.

**Airliner** — пассажирский самолёт.
- Поля: `cabinClasses_`, `ifeSystem_`.
- Методы: `boardPassengers`, `totalSeats`, `availableSeats`, `hasWifi`, `category`.
- Ассоциации: `Aircraft` (наследование).

**CargoPlane** — грузовой самолёт.
- Поля: `cargoCapacity_`, `loadingSystem_`, `loadedCargo_`.
- Методы: `loadCargo`, `unloadCargo`, `availableCapacity`, `canCarry`, `category`.
- Ассоциации: `Aircraft` (наследование).

**PrivateJet** — бизнес-джет.
- Поля: `owner_`, `interiorStyle_`.
- Методы: `isCharter`, `bookCharter`, `luxuryLevel`, `category`.
- Ассоциации: `Aircraft` (наследование), `Passenger`.

**Hangar** — ангар.
- Поля: `number_`, `capacity_`, `aircraft_`.
- Методы: `park`, `release`, `hasSpace`, `occupancy`.
- Ассоциации: `Aircraft`.

### Operations — эксплуатация (10 классов)

**Airport** — аэропорт.
- Поля: `code_`, `name_`, `city_`, `address_`, `international_`.
- Методы: `isInternational`, `distanceTo`, `validateCode`, `localName`.
- Ассоциации: `Address`.

**FlightRoute** — маршрут.
- Поля: `origin_`, `destination_`, `distance_`, `waypoints_`.
- Методы: `calculateDistance`, `estimateDuration`, `addWaypoint`, `isDirect`.
- Ассоциации: `Airport`.

**Flight** — рейс.
- Поля: `number_`, `route_`, `departureDate_`, `arrivalDate_`, `departureTime_`, `arrivalTime_`, `aircraft_`, `status_`, `basePrice_`, `bookedSeats_`, `delayMinutes_`.
- Методы: `durationMinutes`, `availableSeats`, `delay`, `cancel`, `boardPassenger`, `loadFactor`, `isDelayed`, `priceWithTax`; дополнительно `setStatus`.
- Ассоциации: `FlightRoute`, `Aircraft`, `Passenger`, `Date`.

**FlightSchedule** — расписание.
- Поля: `flights_`, `season_`.
- Методы: `addFlight`, `removeFlight`, `findFlights`, `hasConflict`, `flightsOn`.
- Ассоциации: `Flight`, `Date`.

**FlightPlan** — полётный план.
- Поля: `flight_`, `route_`, `cruiseAltitude_`, `fuelRequired_`, `approved_`.
- Методы: `calculateFuel`, `approve`, `reject`, `isValid`, `isApproved`.
- Ассоциации: `Flight`, `FlightRoute`.

**Runway** — взлётно-посадочная полоса.
- Поля: `code_`, `length_`, `width_`, `surface_`, `available_`.
- Методы: `canLand`, `occupy`, `release`, `isSuitable`, `isAvailable`.
- Ассоциации: `Aircraft`.

**Gate** — выход на посадку.
- Поля: `number_`, `terminal_`, `available_`, `flight_`.
- Методы: `assignFlight`, `release`, `isOccupied`, `supportsWideBody`, `isAvailable`.
- Ассоциации: `Terminal`, `Flight`.

**Terminal** — терминал.
- Поля: `name_`, `gates_`, `capacity_`.
- Методы: `addGate`, `findFreeGate`, `totalCapacity`, `isFull`.
- Ассоциации: `Gate`.

**WeatherReport** — метеосводка.
- Поля: `condition_`, `windSpeed_`, `visibility_`, `temperature_`, `timestamp_`.
- Методы: `isSafeForLanding`, `isSafeForTakeoff`, `severity`, `describe`.
- Ассоциации: `Date`.

**NavigationSystem** — навигационное оборудование.
- Поля: `version_`, `lastUpdate_`, `waypointCount_`.
- Методы: `addWaypoint`, `calculateBearing`, `isOutdated`.
- Ассоциации: `Date`.

### Commerce — продажи и лояльность (11 классов)

**Seat** — место в салоне.
- Поля: `number_`, `row_`, `letter_`, `travelClass_`, `available_`, `extraLegroom_`.
- Методы: `reserve`, `release`, `isWindow`, `priceMultiplier`, `isAvailable`, `hasExtraLegroom`.
- Ассоциации: —.

**Ticket** — билет на сегмент.
- Поля: `passenger_`, `flight_`, `seat_`, `travelClass_`, `price_`, `status_`.
- Методы: `checkIn`, `cancel`, `refund`, `changeSeat`, `calculateRefund`, `isRefundable`, `upgradeClass`.
- Ассоциации: `Passenger`, `Flight`, `Seat`, `Money`.

**Booking** — бронирование.
- Поля: `passenger_`, `tickets_`, `status_`, `createdAt_`.
- Методы: `addSegment`, `confirm`, `cancel`, `totalPrice`, `segmentCount`.
- Ассоциации: `Passenger`, `Ticket`, `Date`, `Money`.

**BoardingPass** — посадочный талон.
- Поля: `ticket_`, `gate_`, `boardingTime_`, `sequence_`.
- Методы: `generate`, `validate`, `format`, `isBoardingNow`.
- Ассоциации: `Ticket`, `Gate`.

**Fare** — тариф.
- Поля: `name_`, `basePrice_`, `baggageAllowance_`, `refundable_`, `changeFee_`.
- Методы: `calculateFor`, `isRefundable`, `changeCost`, `describe`.
- Ассоциации: `Flight`, `Money`.

**Payment** — платёж.
- Поля: `amount_`, `method_`, `status_`, `date_`, `transactionId_`, `reason_`.
- Методы: `process`, `refund`, `isSuccessful`, `fail`.
- Ассоциации: `Money`, `Date`.

**Invoice** — счёт.
- Поля: `number_`, `payment_`, `items_`, `taxRate_`.
- Методы: `addItem`, `subtotal`, `total`, `isPaid`.
- Ассоциации: `Payment`, `Money`.

**RefundPolicy** — правила возврата.
- Поля: `refundable_`, `feePercent_`, `daysBefore_`.
- Методы: `calculateRefund`, `isEligible`, `describe`, `isRefundable`.
- Ассоциации: `Ticket`, `Money`.

**PricingEngine** — расчёт цены.
- Поля: `demandFactor_`, `fuelPrice_`, `taxes_`.
- Методы: `calculateTicketPrice`, `applyDiscount`, `seasonalMultiplier`.
- Ассоциации: `Flight`, `Fare`, `Money`.

**LoyaltyProgram** — программа лояльности.
- Поля: `name_`, `tiers_`, `milesPerDollar_`.
- Методы: `accrueMiles`, `redeemMiles`, `tierFor`, `calculateDiscount`.
- Ассоциации: `Money`.

**LoyaltyAccount** — счёт пассажира в программе.
- Поля: `passenger_`, `miles_`, `tier_`, `joinDate_`.
- Методы: `addMiles`, `redeemMiles`, `upgradeTier`, `isElite`.
- Ассоциации: `Passenger`, `Date`.

### Services — сервис (6 классов)

**Baggage** — багаж.
- Поля: `tag_`, `weight_`, `dimensions_`, `passenger_`, `status_`.
- Методы: `checkWeight`, `isOverweight`, `calculateFee`, `track`.
- Ассоциации: `Passenger`, `Money`.

**Cargo** — груз.
- Поля: `id_`, `weight_`, `volume_`, `type_`, `dangerous_`.
- Методы: `calculateCost`, `isDangerous`, `validate`, `describe`.
- Ассоциации: `Money`.

**Meal** — бортпитание.
- Поля: `type_`, `price_`, `calories_`, `vegetarian_`.
- Методы: `isVegetarian`, `describe`, `priceWithTax`.
- Ассоциации: `Money`.

**CateringOrder** — заказ питания на рейс.
- Поля: `flight_`, `meals_`, `delivered_`.
- Методы: `addMeal`, `totalCalories`, `markDelivered`, `cost`, `isDelivered`.
- Ассоциации: `Flight`, `Meal`, `Money`.

**CheckInDesk** — стойка регистрации.
- Поля: `number_`, `terminal_`, `open_`, `queue_`.
- Методы: `open`, `close`, `servePassenger`, `queueLength`, `addToQueue`, `isOpen`.
- Ассоциации: `Terminal`.

**CustomerFeedback** — отзыв пассажира.
- Поля: `passenger_`, `rating_`, `comment_`.
- Методы: `isPositive`, `escalate`, `summary`.
- Ассоциации: `Passenger`.

### Management — управление (10 классов)

**Department** — департамент.
- Поля: `name_`, `employees_`, `budget_`.
- Методы: `addEmployee`, `totalSalary`, `isOverBudget`, `findEmployee`.
- Ассоциации: `Employee`.

**Hub** — хаб авиакомпании.
- Поля: `airport_`, `share_`, `dailyFlights_`.
- Методы: `increaseShare`, `isPrimary`, `describe`.
- Ассоциации: `Airport`.

**MaintenanceRecord** — запись о техобслуживании.
- Поля: `aircraft_`, `mechanic_`, `date_`, `type_`, `cost_`, `completed_`.
- Методы: `complete`, `calculateCost`, `isOverdue`, `describe`, `isCompleted`.
- Ассоциации: `Aircraft`, `Mechanic`, `Date`, `Money`.

**MaintenanceSchedule** — график ТО.
- Поля: `aircraft_`, `intervalDays_`, `lastCheck_`.
- Методы: `scheduleNext`, `isDue`, `postpone`.
- Ассоциации: `Aircraft`, `Date`.

**FlightLog** — журнал рейса.
- Поля: `flight_`, `entries_`, `closed_`.
- Методы: `addEntry`, `close`, `duration`, `summary`, `isClosed`.
- Ассоциации: `Flight`.

**IncidentReport** — инцидент.
- Поля: `flight_`, `severity_`, `description_`, `resolved_`.
- Методы: `escalate`, `resolve`, `isCritical`, `isResolved`.
- Ассоциации: `Flight`.

**EmergencyProcedure** — аварийная процедура.
- Поля: `type_`, `steps_`, `durationMinutes_`.
- Методы: `addStep`, `execute`, `isComplete`.
- Ассоциации: —.

**RevenueReport** — финансовый отчёт.
- Поля: `period_`, `revenue_`, `expenses_`.
- Методы: `profit`, `margin`, `addRevenue`, `addExpense`.
- Ассоциации: `Money`.

**CrewRoster** — месячный график экипажей.
- Поля: `assignments_`, `month_`.
- Методы: `assign`, `unassign`, `crewForFlight`, `isCovered`.
- Ассоциации: `CrewAssignment`, `Crew`, `Flight`.

**AirlineCompany** — корневой агрегат.
- Поля: `name_`, `fleet_`, `employees_`, `routes_`, `hubs_`, `schedule_`, `revenue_`.
- Методы: `hire`, `addAircraft`, `addRoute`, `addHub`, `findFlights`, `totalRevenue`, `paySalaries`, `fleetSize`.
- Ассоциации: `Aircraft`, `Employee`, `FlightRoute`, `Hub`, `FlightSchedule`, `Flight`, `Money`.

## Исключения (18)

Все исключения наследуются от `AirlineException`, который, в свою очередь, наследуется от `std::runtime_error`. Благодаря общей базе любой доменной ошибкой можно управлять одним `catch (const AirlineException&)`.

| Исключение | Когда возникает |
|---|---|
| `AirlineException` | Базовое исключение домена; используется для общих ошибок валидации. |
| `InvalidFlightException` | Некорректные данные или состояние рейса (отрицательная задержка, отмена в полёте, дубликат номера, пустой статус). |
| `FlightNotFoundException` | В графике экипажей нет назначения на указанный рейс. |
| `BookingException` | Ошибки бронирования и регистрации: пустая бронь, повторная регистрация, закрытая стойка, отсутствие билета. |
| `SeatUnavailableException` | Попытка занять занятое место или выбрать место при отсутствии свободных мест. |
| `PaymentException` | Некорректная сумма платежа, повторная оплата, возврат неоплаченного платежа, неверная скидка. |
| `InsufficientFundsException` | Недостаточно миль для списания или повышения класса обслуживания. |
| `InvalidPassengerDataException` | Пустое имя пассажира, отрицательное количество пассажиров, пустой язык. |
| `BaggageLimitExceededException` | Превышение нормы багажа или некорректный лимит/ставка. |
| `CargoCapacityExceededException` | Загрузка груза сверх вместимости грузового самолёта. |
| `InvalidCargoException` | Некорректные масса, объём или тип груза; невозможность разгрузки. |
| `AircraftUnavailableException` | Воздушное судно занято, в полёте, уже в ангаре или ангар переполнен. |
| `CrewUnavailableException` | Неполный экипаж, отсутствие капитана, попытка назначить пустого члена экипажа. |
| `InvalidLicenseException` | Отсутствующий или некорректный номер лицензии пилота, пустой сертификат механика. |
| `WeatherRestrictionException` | Зарезервировано для запрета вылета/посадки по метеоусловиям. |
| `MaintenanceOverdueException` | Просроченное или некорректное ТО, отсутствие ВС в записи о maintenance. |
| `DuplicateBookingException` | Попытка добавить один и тот же билет в бронирование дважды. |
| `InvalidRouteException` | Отсутствующий маршрут, неположительная скорость, пустая точка маршрута. |

## Ассоциации

Всего **105** ассоциаций. Использованы три формы:

- **Композиция / агрегация (поле класса):** `Person` содержит `Passport` и `ContactInfo`; `Aircraft` содержит `AircraftType`, `FuelTank` и `std::vector<Engine>`; `AirlineCompany` содержит флот, сотрудников, маршруты, хабы и расписание; `Invoice` содержит `std::vector<Money>`.
- **Ассоциация по указателю (немонопольная связь):** `Flight` ссылается на `Aircraft`, `FlightRoute` и пассажиров; `Ticket` — на `Passenger`, `Flight`, `Seat`; `CrewAssignment` — на `Crew` и `Flight`; `Gate` — на `Terminal` и `Flight`.
- **Зависимость через параметр метода:** `Pilot::canFly(const AircraftType&)`, `Mechanic::inspect(const Aircraft&)`, `Dispatcher::assignFlight(Flight&, Crew&)`, `RefundPolicy::isEligible(const Ticket&)`, `PricingEngine::calculateTicketPrice(const Flight&, const Fare&)`.

Ключевые цепочки:

```text
AirlineCompany → Fleet (Aircraft) → AircraftType / FuelTank / Engine
AirlineCompany → Employee → Person → Passport / ContactInfo
Flight → FlightRoute → Airport → Address
Flight → Aircraft → Airliner / CargoPlane / PrivateJet
Booking → Ticket → Passenger / Flight / Seat / Money
Payment → Invoice → Money
CrewRoster → CrewAssignment → Crew → Pilot / Employee
```

## Тесты

181 тест GoogleTest, разбитый по модулям:

| Файл | Тестов | Что покрывает |
| --- | --- | --- |
| `test_airline.cpp` | 18 | сквозные сценарии: рейс, билет, бронь, багаж, экипаж, ТО |
| `test_common.cpp` | 29 | Date, Address, ContactInfo, Passport, Visa, Money, Person |
| `test_people.cpp` | 22 | Employee, Pilot, FlightAttendant, Mechanic, Dispatcher, Passenger, Crew, CrewAssignment |
| `test_fleet.cpp` | 22 | AircraftType, FuelTank, Engine, Aircraft и подклассы, Hangar |
| `test_operations.cpp` | 18 | Airport, FlightRoute, Flight, FlightSchedule, FlightPlan, Runway, Gate, Terminal, WeatherReport, NavigationSystem |
| `test_commerce.cpp` | 31 | Seat, Ticket, Booking, BoardingPass, Fare, Payment, Invoice, RefundPolicy, PricingEngine, LoyaltyProgram, LoyaltyAccount |
| `test_services.cpp` | 21 | Baggage, Cargo, Meal, CateringOrder, CheckInDesk, CustomerFeedback |
| `test_management.cpp` | 20 | Department, Hub, MaintenanceRecord, MaintenanceSchedule, FlightLog, IncidentReport, EmergencyProcedure, RevenueReport, CrewRoster, AirlineCompany |

Покрытие строк — 100% (локальный замер OpenCppCoverage), CI на Linux требует не менее 90%.

### Замер покрытия

Windows (OpenCppCoverage):

```powershell
cmake -S lab2 -B lab2/build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCOVERAGE_THRESHOLD=90
cmake --build lab2/build
cmake --build lab2/build --target coverage
```

Linux (lcov):

```bash
cmake -S lab2 -B lab2/build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON -DCOVERAGE_THRESHOLD=90
cmake --build lab2/build
cmake --build lab2/build --target coverage
```

## CI и релизы

На каждый push в любую ветку (включая merge в `main`) GitHub Actions:

1. запускает `cppcheck` по `lab1` и `lab2`;
2. собирает и тестирует оба проекта на Windows и Linux, на Linux проверяет покрытие не ниже 90%;
3. проверяет количественные требования модели lab2;
4. при успехе публикует GitHub Release с четырьмя CLI-бинарниками.

Для обычных пушей создаётся пререлиз `build-<номер запуска>`, для тегов `v*` — обычный релиз с именем тега. Если хотя бы одна сборка или тест упали, релиз не публикуется.
