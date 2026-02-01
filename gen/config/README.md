# DSL Configuration System

Система конфигурации с использованием DSL (Domain-Specific Language) на основе Python dataclasses.

## Структура

```
config/
├── __init__.py           # Главный экспорт всех модулей
├── texture_types.py      # Типы текстур
├── vertex_types.py       # Типы вершин
├── material_types.py     # Типы материалов
├── render_objects.py     # Рендер объекты и LOD
├── config_data.py        # Единый объект конфигурации
└── README.md             # Документация
```

## Использование

### Импорт

```python
# Импорт всех конфигураций
from config import (
    TEXTURE_TYPES, VERTEX_TYPES, MATERIAL_TYPES,
    RENDER_OBJECTS
)

# Импорт конкретных типов
from config import TEXTURE_ALBEDO, VERTEX_PBR, MATERIAL_PBR_OPAQUE

# Импорт единого объекта конфигурации
from config.config_data import CONFIG_DATA

# Импорт классов для создания новых конфигураций
from config import TextureType, VertexType, MaterialType
```

### Создание новых конфигураций

```python
from config import TextureSlot, MaterialType

# Новый материал из доступных значений
textured_material = MaterialType(
    type="material_textured",
    vertex_type="vertex_textured",
    pipeline="pipeline_textured",
    textures=[
        TextureSlot(slot=0, texture_type="texture_albedo"),
    ],
    push_constants=[],
    opaque=True,
)
```

### Доступ к данным

```python
from config import TEXTURE_ALBEDO, VERTEX_PBR
from config.config_data import CONFIG_DATA

# Все поля доступны напрямую
print(TEXTURE_ALBEDO.gpu_format)  # VK_FORMAT_BC7_SRGB_BLOCK
print(TEXTURE_ALBEDO.channels)    # 3

# Итерация по атрибутам
for attr in VERTEX_PBR.attributes:
    print(f"{attr.name}: {attr.format} @ location {attr.location}")

# Единый объект конфигурации со всеми данными
print(f"Textures: {len(CONFIG_DATA.texture_types)}")
print(f"Materials: {len(CONFIG_DATA.material_types)}")
for tex in CONFIG_DATA.texture_types:
    print(f"  {tex.type}: {tex.gpu_format}")
```

## Преимущества DSL

### 1. Типобезопасность
```python
# ❌ Ошибка при создании - channels должен быть от 1 до 4
TextureType(type="bad", color_space="sRGB", channels=5, ...)

# ❌ Ошибка - нельзя изменить frozen dataclass
TEXTURE_ALBEDO.channels = 4
```

### 2. Валидация при создании
```python
# ❌ Ошибка - размеры должны быть степенью 2
TextureType(..., allowed_sizes=[100, 200, 300])

# ❌ Ошибка - дублирующиеся locations
VertexType(..., attributes=[
    VertexAttribute(name="pos", format="Vec3", location=0),
    VertexAttribute(name="norm", format="Vec3", location=0),  # Дубликат!
])
```

### 3. Автодополнение в IDE
IDE предоставляет автодополнение для всех полей и методов.

### 4. Документация через типы
```python
@dataclass(frozen=True)
class TextureType:
    type: Literal["texture_albedo", "texture_normal", ...]
    color_space: Literal["sRGB", "linear"]  # Только эти значения
    channels: int
    alpha: bool
    compression: Literal["BC7", "BC5", "BC4"]
    gpu_format: Literal["VK_FORMAT_BC7_SRGB_BLOCK", ...]
    allowed_sizes: List[int]
```

### 5. Удобное сравнение и хеширование
```python
# Работает благодаря frozen=True
textures = {TEXTURE_ALBEDO, TEXTURE_NORMAL}
if TEXTURE_ALBEDO == TEXTURE_NORMAL:
    print("Same texture type")
```

## Примеры

Для примеров использования см. [gen/test_config.py](../test_config.py) и [gen/main.py](../main.py):

```bash
cd gen
python main.py          # Вывод CONFIG_DATA
python test_config.py   # Тесты конфигурации
```

## Формат данных

Все конфигурации экспортируются как **списки dataclass объектов**, а не словарей:

```python
from config import TEXTURE_TYPES

# TEXTURE_TYPES это List[TextureType], не List[Dict]
for texture in TEXTURE_TYPES:
    print(texture.type)           # Прямой доступ к полям
    print(texture.gpu_format)     # Не texture["gpu_format"]
```

## Добавление новых типов

1. Определите класс с `@dataclass(frozen=True)`
2. Добавьте валидацию в `__post_init__`
3. Создайте экземпляры-константы (UPPER_CASE)
4. Соберите в список для экспорта
5. Добавьте в `__init__.py` и `__all__`

## Единый объект конфигурации

Для удобного доступа ко всей конфигурации используйте `CONFIG_DATA`:

```python
from config.config_data import CONFIG_DATA

# Все компоненты в одном месте
CONFIG_DATA.texture_types      # List[TextureType]
CONFIG_DATA.vertex_types       # List[VertexType]
CONFIG_DATA.material_types     # List[MaterialType]
CONFIG_DATA.render_objects     # List[RenderObject]
CONFIG_DATA.mesh_attribute_mapping  # Dict[str, str]
```
