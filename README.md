# 🔍 Autocomplete Dictionary

A high-performance, Trie-based autocomplete dictionary implementation in C++ that provides lightning-fast word suggestions as you type.

![Autocomplete Dictionary](https://raw.githubusercontent.com/username/Autocomplete--dictionary/main/banner.svg)

## ✨ Features

- **Instant Autocomplete**: Get word suggestions in real-time as you type
- **Efficient Trie Structure**: Optimized for prefix-based searches
- **Memory Efficient**: Shares common prefixes to minimize memory usage
- **Fast Lookup**: O(L) time complexity where L is the length of the prefix
- **Customizable**: Easily extend with your own dictionary files

## 🏗️ Architecture

### Data Structure: Trie

The project uses a **Trie** (prefix tree) data structure, which is perfectly suited for autocomplete functionality:

```
                    Root
                   /    \
                  a      b
                 / \    / \
                p   n  a   e
               /     \ n    \
              p       d      e
             / \              \
            l   p              r
           /     \
          e       l
                   \
                    y
```

Words: "apple", "apply", "and", "band", "beer"

### Component Diagram

```
┌─────────────────┐     ┌─────────────────┐     ┌─────────────────┐
│                 │     │                 │     │                 │
│  Node Class     │◄────┤  Trie Class     │◄────┤  Main Program   │
│                 │     │                 │     │                 │
└─────────────────┘     └─────────────────┘     └─────────────────┘
                                ▲                        │
                                │                        │
                                │                        ▼
                        ┌─────────────────┐     ┌─────────────────┐
                        │                 │     │                 │
                        │ loadDictionary  │     │  wordlist.txt   │
                        │                 │     │                 │
                        └─────────────────┘     └─────────────────┘
```

## 🔄 Program Flow

1. **Initialization**:
   - Create a new Trie data structure
   - Load dictionary words from `wordlist.txt`

2. **User Interaction**:
   - Display menu options (Autocomplete or Quit)
   - Process user selection

3. **Autocomplete Process**:
   ```
   ┌─────────────┐     ┌─────────────┐     ┌─────────────┐     ┌─────────────┐
   │ Get prefix  │────►│ Convert to  │────►│ Navigate to │────►│ Collect all │
   │ from user   │     │ lowercase   │     │ prefix node │     │ child words │
   └─────────────┘     └─────────────┘     └─────────────┘     └─────────────┘
                                                                      │
                                                                      ▼
   ┌─────────────┐     ┌─────────────┐                        ┌─────────────┐
   │ Wait for    │◄────┤ Display     │◄───────────────────────┤ Limit to 15 │
   │ user input  │     │ suggestions │                        │ suggestions │
   └─────────────┘     └─────────────┘                        └─────────────┘
   ```

## 🧠 Core Algorithms

### Word Addition Algorithm

```cpp
void Trie::addWord(string s)
{
    Node* current = root;                  // Start at root
    
    if (s.length() == 0) {                 // Handle empty string
        current->setWordMarker();
        return;
    }
    
    for (int i = 0; i < s.length(); i++) { // For each character
        Node* child = current->findChild(s[i]);
        
        if (child != NULL) {               // If child exists
            current = child;               // Move to that child
        } else {                           // If child doesn't exist
            Node* tmp = new Node();        // Create new node
            tmp->setContent(s[i]);         // Set its character
            current->appendChild(tmp);     // Add as child
            current = tmp;                 // Move to new node
        }
        
        if (i == s.length() - 1)           // If last character
            current->setWordMarker();      // Mark as word end
    }
}
```

### Autocomplete Algorithm

```cpp
bool Trie::autoComplete(string s, vector<string> &res)
{
    Node* current = root;                  // Start at root
    
    // Navigate to the end of the prefix
    for (int i = 0; i < s.length(); i++) {
        Node* tmp = current->findChild(s[i]);
        if (tmp == NULL)                   // Prefix not found
            return false;
        current = tmp;                     // Move to next node
    }
    
    // Recursively find all words with this prefix
    char c[100];
    strcpy(c, s.c_str());                  // Copy prefix to buffer
    bool loop = true;
    parseTree(current, c, res, loop);      // Collect words
    
    return true;
}
```

## 🛠️ Technical Implementation

### Node Class

The Node class represents a single character in the Trie:

- **Properties**:
  - `mContent`: The character stored in this node
  - `mMarker`: Boolean flag indicating if this node is the end of a word
  - `mChildren`: Vector of pointers to child nodes

- **Methods**:
  - Constructor/Destructor
  - Character content getters/setters
  - Word marker getters/setters
  - Child node management

### Trie Class

The Trie class manages the entire data structure:

- **Properties**:
  - `root`: Pointer to the root node of the Trie

- **Methods**:
  - `addWord`: Adds a word to the Trie
  - `autoComplete`: Finds words with a given prefix
  - `parseTree`: Recursively collects words from a given node

## 📊 Performance Analysis

- **Time Complexity**:
  - Word Addition: O(L) where L is the word length
  - Autocomplete Search: O(L + N) where L is the prefix length and N is the number of matching words
  
- **Space Complexity**:
  - O(ALPHABET_SIZE × N × L) where N is the number of words and L is the average word length
  - Optimized by sharing common prefixes

## 🚀 Getting Started

### Prerequisites

- C++ compiler (supporting C++11 or later)
- Standard C++ libraries

### Compilation

```bash
g++ -o autocomplete Dic.cpp
```

### Running the Program

```bash
./autocomplete
```

### Usage Example

1. The program loads the dictionary from `wordlist.txt`
2. Select option 1 for Autocomplete
3. Enter the beginning letters of a word
4. View up to 15 suggestions that match your input

## 🔧 Customization

You can customize the dictionary by modifying the `wordlist.txt` file. Each word should be on a separate line.

## 🧪 Future Improvements

- Implement proper memory management (destructor)
- Add spell-check functionality
- Rank suggestions by frequency of use
- Support for special characters and non-English languages
- Add a graphical user interface

## 👨‍💻 Author

- **Manan Jain**

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.
