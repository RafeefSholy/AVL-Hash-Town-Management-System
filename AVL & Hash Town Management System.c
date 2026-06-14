



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TABLE_SIZE 100

// Structure for AVL Tree Node
struct AVLNode {
    char district[30]; // Name of the district
    char town[30];     // Name of the town
    int population;    // Population of the town
    int elevation;     // Elevation of the town in meters
    char hasMunicipality[5]; // "yes" or "no" indicating if the town has a municipality
    int height;        // Height of the node in the AVL tree
    struct AVLNode* left;  // Pointer to the left child
    struct AVLNode* right; // Pointer to the right child
};


// Structure for Hash Table Entry
struct HashEntry {
    char town[30];
    char district[30];
    int population;
    int elevation;
    char hasMunicipality[5];
    struct HashEntry* next; 
};

// Hash Table Array
struct HashEntry* hashTable[TABLE_SIZE] = {NULL};

// Utility Functions
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}




// Function to create a new AVL node
struct AVLNode* createNode(char* district, char* town, int population, int elevation, char* hasMunicipality) {
    struct AVLNode* node = (struct AVLNode*)malloc(sizeof(struct AVLNode));
    strcpy(node->district, district);
    strcpy(node->town, town);
    node->population = population;
    node->elevation = elevation;
    strcpy(node->hasMunicipality, hasMunicipality);
    node->height = 1; // New node is initially added at leaf
    node->left = node->right = NULL;
    return node;
}

// Function to get the height of a node
int height(struct AVLNode* node) {
    if (node == NULL) {
        return 0;
    } else {
        return node->height;
    }
}


// Function to get the balance factor of a node
int getBalance(struct AVLNode* node) {
    if (node == NULL) {
        return 0;
    } else {
        return height(node->left) - height(node->right);
    }
}


// Function to perform a right rotation
struct AVLNode* rightRotate(struct AVLNode* y) {
    struct AVLNode* x = y->left;
    struct AVLNode* T = x->right;

    // Perform rotation
    x->right = y;
    y->left = T;


    // Update heights
if (height(y->left) > height(y->right)) {
    y->height = 1 + height(y->left);
} else {
    y->height = 1 + height(y->right);
}

if (height(x->left) > height(x->right)) {
    x->height = 1 + height(x->left);
} else {
    x->height = 1 + height(x->right);
}

    // Return new root
    return x;
}

// Function to perform a left rotation
struct AVLNode* leftRotate(struct AVLNode* x) {
    struct AVLNode* y = x->right;
    struct AVLNode* T = y->left;

    // Perform rotation
    y->left = x;
    x->right = T;

    // Update heights
   // Update height of x
if (height(x->left) > height(x->right)) {
    x->height = 1 + height(x->left);
} else {
    x->height = 1 + height(x->right);
}

// Update height of y
if (height(y->left) > height(y->right)) {
    y->height = 1 + height(y->left);
} else {
    y->height = 1 + height(y->right);
}

    // Return new root
    return y;
}

// Function to insert a new node into the AVL tree
struct AVLNode* insert(struct AVLNode* node, char* district, char* town, int population, int elevation, char* hasMunicipality) {
    if (!node) // If the tree is empty, return a new node
        return createNode(district, town, population, elevation, hasMunicipality);

    // Perform standard BST insertion
    if (strcmp(town, node->town) < 0)
        node->left = insert(node->left, district, town, population, elevation, hasMunicipality);
    else if (strcmp(town, node->town) > 0)
        node->right = insert(node->right, district, town, population, elevation, hasMunicipality);
    else 
        return node;

    // Update height of this ancestor node
     node->height = 1 + max(height(node->left), height(node->right));

    // Get the balance factor to check if this node became unbalanced
    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && strcmp(town, node->left->town) < 0)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && strcmp(town, node->right->town) > 0)
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && strcmp(town, node->left->town) > 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && strcmp(town, node->right->town) < 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node; // Return the (unchanged) node pointer
}

// In-order traversal to print towns alphabetically
void inOrder(struct AVLNode* root) {
    if (root) {
        inOrder(root->left);
        printf("District: %s, Town: %s, Population: %d, Elevation: %d, Municipality: %s\n",
               root->district, root->town, root->population, root->elevation, root->hasMunicipality);
        inOrder(root->right);
    }
}



struct AVLNode* minValueNode(struct AVLNode* node) {
    struct AVLNode* current = node;
    while (current->left)
        current = current->left;
    return current;
}

struct AVLNode* deleteNode(struct AVLNode* root, char* town) {
    if (!root)
        return root;

    if (strcmp(town, root->town) < 0)
        root->left = deleteNode(root->left, town);
    else if (strcmp(town, root->town) > 0)
        root->right = deleteNode(root->right, town);
    else {
        if (!root->left || !root->right) {
            struct AVLNode* temp;
if (root->left) {
    temp = root->left;
} else {
    temp = root->right;
}

            free(root);
            return temp;
        }
        struct AVLNode* temp = minValueNode(root->right);
        strcpy(root->town, temp->town);
        strcpy(root->district, temp->district);
        root->population = temp->population;
        root->elevation = temp->elevation;
        strcpy(root->hasMunicipality, temp->hasMunicipality);
        root->right = deleteNode(root->right, temp->town);
    }

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

struct AVLNode* search(struct AVLNode* root, char* town) {
    if (!root || strcmp(root->town, town) == 0)
        return root;

    if (strcmp(town, root->town) < 0)
        return search(root->left, town);
    else
        return search(root->right, town);
}

void loadFromFile(struct AVLNode** root, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char district[30], town[30], hasMunicipality[5];
        int population, elevation;
        sscanf(line, " %[^:]:%[^:]:%d:%d:%s", district, town, &population, &elevation, hasMunicipality);
        *root = insert(*root, district, town, population, elevation, hasMunicipality);
    }
    fclose(file);
}

void saveToFile(struct AVLNode* root, FILE* file) {
    if (root) {
        saveToFile(root->left, file);
        fprintf(file, "%s:%s:%d:%d:%s\n", root->district, root->town, root->population, root->elevation, root->hasMunicipality);
        saveToFile(root->right, file);
    }
}

void saveTree(struct AVLNode* root, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }
    saveToFile(root, file);
    fclose(file);
}






///////////////////////////////////    Hash Table Functions ////////////////////////////////////////////
unsigned int hash(char* key) {
    unsigned int hash = 0;
    while (*key)
        hash = (hash * 31) + *key++;
    return hash % TABLE_SIZE;
}

void insertHashTable(char* town, char* district, int population, int elevation, char* hasMunicipality) {
    unsigned int index = hash(town);
    struct HashEntry* newEntry = (struct HashEntry*)malloc(sizeof(struct HashEntry));
    strcpy(newEntry->town, town);
    strcpy(newEntry->district, district);
    newEntry->population = population;
    newEntry->elevation = elevation;
    strcpy(newEntry->hasMunicipality, hasMunicipality);
    newEntry->next = hashTable[index];
    hashTable[index] = newEntry;
}

struct HashEntry* searchHashTable(char* town) {
    unsigned int index = hash(town);
    struct HashEntry* entry = hashTable[index];

    while (entry) {
        if (strcmp(entry->town, town) == 0)
            return entry;
        entry = entry->next;
    }
    printf("Town not found!\n");
    return NULL;
}

void deleteFromHashTable(char* town) {
    unsigned int index = hash(town);
    struct HashEntry* entry = hashTable[index];
    struct HashEntry* prev = NULL;

    while (entry) {
        if (strcmp(entry->town, town) == 0) {
            if (prev)
                prev->next = entry->next;
            else
                hashTable[index] = entry->next;

            free(entry);
            printf("Town deleted successfully.\n");
            return;
        }
        prev = entry;
        entry = entry->next;
    }
    printf("Town not found!\n");
}

void displayHashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Index %d: ", i);
        struct HashEntry* entry = hashTable[i];
        if (!entry) {
            printf("Empty\n");
            continue;
        }
        while (entry) {
            printf(" -> [%s, %s, %d, %d, %s]", entry->town, entry->district, entry->population, entry->elevation, entry->hasMunicipality);
            entry = entry->next;
        }
        printf("\n");
    }
}

void saveHashTableToFile(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++) {
        struct HashEntry* entry = hashTable[i];
        while (entry) {
            fprintf(file, "%s:%s:%d:%d:%s\n", entry->district, entry->town, entry->population, entry->elevation, entry->hasMunicipality);
            entry = entry->next;
        }
    }
    fclose(file);
}







int main() {
    struct AVLNode* root = NULL; // AVL tree root
    int choice;

    // Load data into AVL Tree
    loadFromFile(&root, "districts.txt");

    do {
        printf("\nMenu:\n");
        printf("1. Insert Town into AVL Tree\n");
        printf("2. Delete Town from AVL Tree\n");
        printf("3. Display Towns Alphabetically\n");
        printf("4. Search for a Town in AVL Tree\n");
        printf("5. List Towns by Population Threshold\n");
        printf("6. Save AVL Tree to File\n");
        printf("7. Insert Town into Hash Table\n");
        printf("8. Search for a Town in Hash Table\n");
        printf("9. Delete Town from Hash Table\n");
        printf("10. Display Hash Table\n");
        printf("11. Save Hash Table to File\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        char district[30], town[30], hasMunicipality[5];
        int population, elevation, threshold;

        switch (choice) {
            case 1:
                printf("Enter district: ");
                scanf("%s", district);
                printf("Enter town: ");
                scanf("%s", town);
                printf("Enter population: ");
                scanf("%d", &population);
                printf("Enter elevation: ");
                scanf("%d", &elevation);
                printf("Has municipality (yes/no): ");
                scanf("%s", hasMunicipality);
                root = insert(root, district, town, population, elevation, hasMunicipality);
                break;

            case 2:
                printf("Enter town name to delete: ");
                scanf("%s", town);
                root = deleteNode(root, town);
                break;

            case 3:
                printf("Towns in Alphabetical Order:\n");
                inOrder(root);
                break;

            case 4:
                printf("Enter town name to search: ");
                scanf("%s", town);
                struct AVLNode* result = search(root, town);
                if (result) {
                    printf("Found: %s:%s:%d:%d:%s\n", result->district, result->town, result->population, result->elevation, result->hasMunicipality);
                } else {
                    printf("Town not found!\n");
                }
                break;

            case 5:
                printf("Enter population threshold: ");
                scanf("%d", &threshold);
                printf("Towns with population greater than %d:\n", threshold);
                listByPopulation(root, threshold);
                break;

            case 6:
                saveTree(root, "towns.txt");
                printf("AVL Tree saved to towns.txt\n");
                break;

            case 7:
                printf("Enter district: ");
                scanf("%s", district);
                printf("Enter town: ");
                scanf("%s", town);
                printf("Enter population: ");
                scanf("%d", &population);
                printf("Enter elevation: ");
                scanf("%d", &elevation);
                printf("Has municipality (yes/no): ");
                scanf("%s", hasMunicipality);
                insertHashTable(town, district, population, elevation, hasMunicipality);
                break;

            case 8:
                printf("Enter town name to search: ");
                scanf("%s", town);
                struct HashEntry* hashResult = searchHashTable(town);
                if (hashResult) {
                    printf("Found: %s:%s:%d:%d:%s\n", hashResult->district, hashResult->town, hashResult->population, hashResult->elevation, hashResult->hasMunicipality);
                }
                break;

            case 9:
                printf("Enter town name to delete: ");
                scanf("%s", town);
                deleteFromHashTable(town);
                break;

            case 10:
                displayHashTable();
                break;

            case 11:
                saveHashTableToFile("towns.txt");
                printf("Hash Table saved to towns.txt\n");
                break;

            case 12:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 12);

    return 0;
}


















