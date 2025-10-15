#include<iostream> // For input/output operations
#include<fstream> // For file handling operations
#include<vector> // For using dynamic arrays (vectors)
#include<string> // For string manipulation
#include<set> // For storing unique elements
#include<algorithm> // For algorithms like transform
#include<string.h> // For string functions like strcpy, strcat
#include<iomanip> // For input/output manipulators
#include<stdio.h> // For standard input/output operations
#include<conio.h> // For console input/output functions like getch()

using namespace std; // Using the standard namespace to avoid prefixing std::


class Node // Node class represents each character in the Trie data structure
{
public:
    Node() // Constructor initializes a new node
    {
        mContent = ' ';   // Initializing the character content as blank space
        mMarker = false;  // Initially not an endpoint of a word
    }
    ~Node() {} // Destructor (empty as no dynamic memory allocation in the node itself)
    char content() // Returns the character stored in this node
    {
        return mContent;
    }
    void setContent(char c) // Sets the character for this node
    {
        mContent = c;
    }
    bool wordMarker() // Checks if this node marks the end of a word
    {
        return mMarker;
    }
    void setWordMarker() // Marks this node as the end of a word
    {
        mMarker = true;
    }
    Node* findChild(char c) // Finds a child node with the given character
    {
    for ( int i = 0; i < mChildren.size(); i++ ) // Iterates through all children
    {
        Node* tmp = mChildren.at(i); // Gets the child at position i
        if ( tmp->content() == c ) // Checks if this child has the character we're looking for
        {
            return tmp; // Returns the child if found
        }
    }

    return NULL; // Returns NULL if no child with the given character is found
   }
    void appendChild(Node* child) // Adds a new child node
    {
        mChildren.push_back(child); // Adds the child to the end of the children vector
    }
    vector<Node*> children() // Returns all children of this node
    {
        return mChildren;
    }

private:
    char mContent; // The character stored in this node
    bool mMarker; // Flag indicating if this node is the end of a word
    vector<Node*> mChildren; // Vector storing pointers to all child nodes
};

class Trie // Trie data structure for efficient word storage and retrieval
{
public:
    Trie(); // Constructor
    ~Trie(); // Destructor
    void addWord(string s); // Adds a word to the trie
    bool searchWord(string s); // Searches for a word in the trie
    bool autoComplete(string s,vector<string>&); // Finds all words with given prefix
    void parseTree(Node *current,char * s,vector<string>&,bool &loop); // Helper for autoComplete
private:
    Node* root; // Root node of the trie
};
Trie::Trie() // Constructor initializes the trie with an empty root node
{
    root = new Node(); // Create a new root node
}

Trie::~Trie() // Destructor should free all allocated memory
{
    // Free memory (implementation not complete)
}

void Trie::addWord(string s) // Adds a word to the trie
{
    Node* current = root; // Start at the root

    if ( s.length() == 0 ) // If empty string
    {
        current->setWordMarker(); // Mark root as end of an empty word
        return;
    }

    for ( int i = 0; i < s.length(); i++ ) // Process each character
    {
        Node* child = current->findChild(s[i]); // Look for child with current character
        if ( child != NULL ) // If child exists
        {
            current = child; // Move to that child
        }
        else // If child doesn't exist
        {
            Node* tmp = new Node(); // Create new node
            tmp->setContent(s[i]); // Set its character
            current->appendChild(tmp); // Add it as a child
            current = tmp; // Move to the new node
        }
        if ( i == s.length() - 1 ) // If last character
            current->setWordMarker(); // Mark as end of word
    }
}

bool Trie::autoComplete(std::string s, std::vector<string> &res) // Find words with given prefix
{
    Node *current=root; // Start at root

    for ( int i = 0; i < s.length(); i++ ) // Navigate to the end of the prefix
    {
        Node* tmp = current->findChild(s[i]); // Find child with current character
        if ( tmp == NULL ) // If character not found
            return false; // Prefix not in trie
        current = tmp; // Move to that child
    }

    char c[100]; // Buffer to hold the current word
    strcpy(c,s.c_str()); // Copy prefix to buffer
    bool loop=true; // Control flag for recursion
    parseTree(current,c,res,loop); // Find all words with this prefix
    return true; // Successfully found words

}

void Trie::parseTree(Node *current, char *s, std::vector<string> &res, bool& loop) // Recursive helper for autoComplete
{
    char k[100]= {0}; // Buffer for current word path
    char a[2]= {0}; // Buffer for current character
    if(loop) // If still collecting words
    {
        if(current!=NULL) // If node exists
        {
            if(current->wordMarker()==true) // If this node marks end of a word
            {
                res.push_back(s); // Add word to results
                if(res.size()>15) // Limit to 15 suggestions
                    loop=false; // Stop collecting if limit reached
            }
            vector<Node *> child=current->children(); // Get all children
            for(int i=0; i<child.size() && loop; i++) // Process each child
            {
                strcpy(k,s); // Copy current word path
                a[0]=child[i]->content(); // Get child's character
                a[1]='\0'; // Null terminate
                strcat(k,a); // Append character to word
                if(loop) // If still collecting
                    parseTree(child[i],k,res,loop); // Recursively process child
            }
        }
    }
}

bool loadDictionary(Trie* trie, string filename) // Loads words from a file into the trie
{
    ifstream words; // File stream for reading words
    ifstream input; // Unused file stream

    words.open(filename.c_str()); // Open the dictionary file

    if(!words.is_open()) // Check if file opened successfully
    {
        cout<<"Dictionary file Not Open"<<endl; // Error message
        return false; // Return failure
    }

    while(!words.eof()) // Read until end of file
    {
        char s[100]; // Buffer to store each word
        words >> s; // Read a word from file
        trie->addWord(s); // Add word to trie
    }
    return true; // Return success
}

int main() // Main function - entry point of program
{
	system("color 1E"); // Set console color (Windows-specific)
    Trie* trie = new Trie(); // Create a new trie
    char mod; // Unused variable
    int mode; // Variable to store user's menu choice

    cout<<"Dictionary Loaded!"<<endl; // Initial message

    loadDictionary(trie,"wordlist.txt"); // Load dictionary from file

    while(1) // Infinite loop for program menu
    {
        cout<<endl<<endl; // Print blank lines
        cout<<"Interactive mode,press "<<endl; // Menu header
        cout<<"1: Auto Complete Feature"<<endl; // Option 1
        cout<<"2: Quit"<<endl<<endl; // Option 2

        cin>>mode; // Get user choice

        switch(mode) // Process user choice
        {
        case 1: // Auto complete feature
        {
            string s; // Variable to store user input
            cout<<"Enter initials letters for word completion:"<<endl; // Prompt
            cin>>s; // Get prefix from user
            transform(s.begin(), s.end(), s.begin(), ::tolower); // Convert to lowercase
                                                                 // This applies tolower to each character

            vector<string> autoCompleteList; // Vector to store suggestions
            trie->autoComplete(s,autoCompleteList); // Get autocomplete suggestions

            if(autoCompleteList.size()==0) // If no suggestions found
            {
                cout<<"No suggestions"<<endl; // Inform user
            }
            else // If suggestions found
            {
                cout<<"Autocomplete reply :"<<endl; // Header for suggestions
                for(int i=0; i<autoCompleteList.size(); i++) // Loop through all suggestions
                {
                    cout<<"\t\t\t"<<autoCompleteList[i]<<endl; // Display each suggestion
                }
                cout<<"Thank you for using auto complete \n Developed by \n Manan Jain  \n Press any key to continue..."; // Credits
                getch(); // Wait for key press
                system("clear"); // Clear screen (should be "cls" on Windows)
            }
        }
        continue; // Continue to next iteration

        case 2: // Quit option
            delete trie; // Free memory
            return 0; // Exit program

        default: // Invalid choice
            cout<<"Sorry, wrong choice.\nPress aby key to continue."; // Error message
            getch(); // Wait for key press
            continue; // Continue to next iteration
        }
    }
}
