# Document Editor: Bad Design vs Good Design

This example compares a document editor implemented as one tightly-coupled class with a design that separates document elements, document structure, rendering, and persistence.

## Files

| File | Purpose |
| --- | --- |
| [`bad-design.cpp`](./bad-design.cpp) | Stores text and image paths in one `vector<string>` and identifies images from their file extension at render time. |
| [`good-design.cpp`](./good-design.cpp) | Uses polymorphic document elements and a separate persistence abstraction. |
| [`document.txt`](./document.txt) | Output generated when either editor saves a document. |

## Bad Design

`bad-design.cpp` puts document content, type detection, rendering, and file storage inside `DocumentEditor`.

```cpp
class DocumentEditor {
    vector<string> documentElements;

    string renderDocument();
    void saveToFile();
};
```

Problems with this approach:

- Text and images are both stored as plain strings.
- Rendering uses a file-extension check to decide that an element is an image.
- Adding elements such as a heading, table, hyperlink, or code block requires changing `renderDocument()`.
- Rendering and file persistence are handled by the same class.
- Replacing file storage with database storage also requires changing the editor.

Run and compile:

```powershell
g++ .\bad-design.cpp -o .\bad-design.exe
.\bad-design.exe
```

## Good Design

`good-design.cpp` separates the system into these responsibilities:

### `DocumentElement`

The `DocumentElement` abstraction defines what every element must provide:

```cpp
class DocumentElement {
public:
    virtual string render() = 0;
};
```

Concrete elements override `render()`:

- `TextElement` renders text.
- `ImageElement` renders an image placeholder.
- `NewLineElement` renders a line break.
- `TabSpaceElement` renders a tab.

Adding a new element only requires a new `DocumentElement` subclass. Existing rendering code does not need to inspect element types or change.

### `Document`

`Document` owns the ordered collection of document elements and delegates rendering to each element:

```cpp
string Document::render() {
    string result;
    for (auto element : documentElements) {
        result += element->render();
    }
    return result;
}
```

### `Persistence`

`Persistence` is an abstraction for saving document data:

```cpp
class Persistence {
public:
    virtual void save(string data) = 0;
};
```

`FileStorage` implements saving to `document.txt`. `DBStorage` is a placeholder showing that another storage implementation can be supplied. `DocumentEditor` depends on the `Persistence` abstraction rather than a specific storage class.

### `DocumentEditor`

`DocumentEditor` coordinates document operations:

- Adds text.
- Adds images.
- Adds formatting elements such as lines and tabs.
- Requests document rendering.
- Delegates saving to the configured persistence object.

Run and compile:

```powershell
g++ .\good-design.cpp -o .\good-design.exe
.\good-design.exe
```

## SOLID Principles Demonstrated

| Principle | Applied in this example |
| --- | --- |
| **Single Responsibility** | `Document` manages content, `DocumentElement` subclasses format their own content, and `Persistence` implementations handle storage. |
| **Open/Closed** | New document elements can be added through subclasses without modifying the existing document rendering loop. |
| **Liskov Substitution** | Any `DocumentElement` subclass can be used wherever `DocumentElement*` is expected. |
| **Interface Segregation** | The element and persistence abstractions expose only the operations needed by their clients. |
| **Dependency Inversion** | `DocumentEditor` and `Document` use abstractions instead of depending directly on file or database storage details. |

## Key Takeaway

The bad design uses runtime type guessing and combines several responsibilities. The good design replaces those checks with polymorphism and uses abstractions to make the system easier to extend, test, and replace.
