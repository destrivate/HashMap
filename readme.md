![HashMap](assets/HashMap.png)

<p align="center">Hash — header-only библиотека на C (совместимая с C++), реализующая хеш-таблицу (HashMap). На данный момент поддерживаются только строковые ключи и значения.</p>

![APIReferenceBanner](assets/APIReferenceBanner.png)

### C API (`hashmap.h`)

Ниже приведены базовые функции ядра на языке C.

| Сигнатура | Назначение | Результат |
|---|---|---|
| `static inline unsigned long hash_str_djb2(const char* str)` | Вычисляет числовой хеш строки по алгоритму DJB2. | Возвращает беззнаковое длинное целое (`unsigned long`) — хеш-значение переданной строки |
| `static inline HashMap* hashmap_create()` | Создает и инициализирует новую пустую хеш-таблицу с начальной емкостью `MAP_INITIAL_CAP` (16). | Возвращает указатель на созданную структуру `HashMap` или `NULL` при ошибке выделения памяти. |
| `static inline bool hashmap_resize(HashMap* map)` | Увеличивает емкость хеш-таблицы в 2 раза. | Возвращает `true` при успешном расширении или `false` при нехватке памяти. |
| `static inline bool hashmap_set(HashMap* map, const char *key, const char* value)` | Добавляет новую пару «ключ-значение» или перезаписывает значение существующего ключа. | Возвращает `true` при успешной записи или `false` при ошибке. |
| `static inline const char* hashmap_get(HashMap* map, const char* key)` | Ищет элемент в хеш-таблице по заданному ключу. | Возвращает указатель на строку-значение (`char*`), если ключ найден, или `NULL`, если ключ отсутствует. |
| `static inline void hashmap_free(HashMap* map)` | Освобождает память. | Ничего не возвращает. |

### C++ API (`hashmap.hpp`)

Ниже приведены базовые функции ядра на языке C++.

| Сигнатура | Назначение | Результат |
|---|---|---|
| `SOON.` | SOON. | SOON. |

![License](assets/LicenseBanner.png)

Проект распространяется на условиях лицензии [MIT](LICENSE).

![End](assets/End.png)
