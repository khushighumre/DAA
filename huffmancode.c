
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    char data;
    int freq;
    struct Node *left, *right;
};

struct Node* createNode(char data, int freq)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = data;
    newNode->freq = freq;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int findMin(struct Node* nodes[], int size)
{
    int min = 0;

    for(int i = 1; i < size; i++)
    {
        if(nodes[i]->freq < nodes[min]->freq)
            min = i;
    }

    return min;
}

struct Node* buildHuffmanTree(char ch[], int freq[], int n)
{
    struct Node* nodes[100];
    int size = n;

    for(int i = 0; i < n; i++)
        nodes[i] = createNode(ch[i], freq[i]);

    while(size > 1)
    {
        int min1 = findMin(nodes, size);
        struct Node* left = nodes[min1];

        nodes[min1] = nodes[size - 1];
        size--;

        int min2 = findMin(nodes, size);
        struct Node* right = nodes[min2];

        nodes[min2] = nodes[size - 1];
        size--;

        struct Node* newNode = createNode('$', left->freq + right->freq);

        newNode->left = left;
        newNode->right = right;

        nodes[size] = newNode;
        size++;
    }

    return nodes[0];
}

void generateCodes(struct Node* root, int code[], int top,
                   int freq[], int *totalBits)
{
    if(root->left)
    {
        code[top] = 0;
        generateCodes(root->left, code, top + 1, freq, totalBits);
    }

    if(root->right)
    {
        code[top] = 1;
        generateCodes(root->right, code, top + 1, freq, totalBits);
    }

    if(!root->left && !root->right)
    {
        printf("%c\t%d\t", root->data, root->freq);

        for(int i = 0; i < top; i++)
            printf("%d", code[i]);

        if(top == 0)
            printf("0");

        printf("\n");

        *totalBits += root->freq * (top == 0 ? 1 : top);
    }
}

int main()
{
    int n;
    char ch[100];
    int freq[100];
    int code[100];

    printf("Enter no. of characters: ");
    scanf("%d", &n);

    printf("Enter char & their frequencies:\n");

    for(int i = 0; i < n; i++)
        scanf(" %c %d", &ch[i], &freq[i]);

    struct Node* root = buildHuffmanTree(ch, freq, n);

    int totalBits = 0;
    int totalFreq = 0;

    printf("\nCharacter\tFrequency\tHuffman Code\n");

    generateCodes(root, code, 0, freq, &totalBits);

    for(int i = 0; i < n; i++)
        totalFreq += freq[i];

    int bitsPerChar = 0;
    int temp = n - 1;

    while(temp > 0)
    {
        bitsPerChar++;
        temp /= 2;
    }

    if(bitsPerChar == 0)
        bitsPerChar = 1;

    int originalBits = totalFreq * bitsPerChar;

    printf("\n--- Compression Analysis ---\n");
    printf("Total frequency = %d\n", totalFreq);
    printf("Fixed Length Encoding = %d bits\n", originalBits);
    printf("Huffman Encoding = %d bits\n", totalBits);

    return 0;
}

/*
Time Complexity: Best O(n^2), Average O(n^2), Worst O(n^2) [O(n log n) with min-heap]
Space Complexity: O(n) | Auxiliary Space: O(n) [Huffman tree + code array]
Note: Generates optimal prefix-free variable-length codes (shorter for frequent chars).
*/
