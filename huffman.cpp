//This file, written by Timothy Zhang, consists of functions that create and interpret Huffman trees and codes.
#include "bits.h"
#include "treenode.h"
#include "huffman.h"
#include "map.h"
#include "vector.h"
#include "priorityqueue.h"
#include "strlib.h"
#include "SimpleTest.h"  // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

/**
 * Given a Queue<Bit> containing the compressed message bits and the encoding tree
 * used to encode those bits, decode the bits back to the original message text.
 *
 * You can assume that tree is a well-formed non-empty encoding tree and
 * messageBits queue contains a valid sequence of encoded bits.
 *
 * Your implementation may change the messageBits queue however you like. There
 * are no requirements about what it should look like after this function
 * returns. The encoding tree should be unchanged.
 */


string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits) {
    string ans = "";
    EncodingTreeNode* node = tree;

    while(!messageBits.isEmpty()){
        Bit temp = messageBits.dequeue();
        if(temp == 0){
            node = tree->zero;
        }
        if(temp == 1){
            node = tree->one;
        }

        if(node->isLeaf()){
            ans += node->ch;
            node = tree;
        }

    }
    return ans;
}

/**
 * Reconstruct encoding tree from flattened form Queue<Bit> and Queue<char>.
 *
 * You can assume that the queues are well-formed and represent
 * a valid encoding tree.
 *
 * Your implementation may change the queue parameters however you like. There
 * are no requirements about what they should look like after this function
 * returns.
 *
 */

//The function unflattenTree receives a queue that indicates tree shapes and then receives all the treeLeaves to return a treenode
EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    if(treeShape.isEmpty()){
        return nullptr;
    }

    Bit temp = treeShape.dequeue();

    if(temp == 0){
        char tempChar = treeLeaves.dequeue();
        return new EncodingTreeNode(tempChar);
    }

    else{
        return new EncodingTreeNode(unflattenTree(treeShape, treeLeaves), unflattenTree(treeShape, treeLeaves));

    }

}

/**
 * Decompress the given EncodedData and return the original text.
 *
 * You can assume the input data is well-formed and was created by a correct
 * implementation of compress.
 *
 * Your implementation may change the data parameter however you like. There
 * are no requirements about what it should look like after this function
 * returns.
 *
 */

string decompress(EncodedData& data) {

    EncodingTreeNode* root = unflattenTree(data.treeShape, data.treeLeaves);
    string result = decodeText(root, data.messageBits);

    deallocateTree(root);
    return result;
}

/**
 * Constructs an optimal Huffman coding tree for the given text, using
 * the algorithm described in lecture.
 *
 * Reports an error if the input text does not contain at least
 * two distinct characters.
 *
 * When assembling larger trees out of smaller ones, make sure to set the first
 * tree dequeued from the queue to be the zero subtree of the new tree and the
 * second tree as the one subtree.
 *
 */

//The function buildHuffmanTree builds a Huffman tree according to the string text.
EncodingTreeNode* buildHuffmanTree(string text) {
    Map<char, int> weights;
    for(char x: text){
        weights[x]++;
    }

    PriorityQueue<EncodingTreeNode*> PQArray;

    for(char x: weights){
        int a = weights[x];
        EncodingTreeNode* newNode = new EncodingTreeNode(x);
        PQArray.enqueue(newNode, a);
    }

    while(PQArray.size()>1){
        int priority1 = PQArray.peekPriority();
        EncodingTreeNode* zero = PQArray.dequeue();
        int priority2 = PQArray.peekPriority();
        EncodingTreeNode* one= PQArray.dequeue();
        EncodingTreeNode* parent = new EncodingTreeNode(zero, one);
        PQArray.enqueue(parent, priority1 + priority2);
    }

    return PQArray.dequeue();
//

}

/**
 * Given a string and an encoding tree, encode the text using the tree
 * and return a Queue<Bit> of the encoded bit sequence.
 *
 * You can assume tree is a valid non-empty encoding tree and contains an
 * encoding for every character in the text.
 *
 *
 */

//this is a helper function that creates corresponding queue bits to each different character.
void fillCharacterBit(EncodingTreeNode*tree,  Map<char, Queue<Bit>> &table,  Queue<Bit> path){

    if(tree==nullptr){
        return ;
    }

    if(tree->isLeaf()){
        char c = tree->getChar();
        table[c] = path;
        return ;
    }



    path.enqueue(0);
    fillCharacterBit(tree->zero, table, path);
    path.dequeue();

    path.enqueue(1);
    fillCharacterBit(tree->one, table, path);
    path.dequeue();
}


//This function, given a string and an encoding tree, encode the text using the tree and return a Queue<Bit> of the encoded bit sequence.
Queue<Bit> encodeText(EncodingTreeNode* tree, string text) {

    Map<char, Queue<Bit>> table;
    Queue<Bit> path;
    fillCharacterBit(tree, table, path);


    Queue<Bit> result;
    for(char c: text){
        Queue<Bit> charBits = table[c];
        while(!charBits.isEmpty()){
            result.enqueue(charBits.dequeue());
        }

    }
    return result;

}

/**
 * Flatten the given tree into a Queue<Bit> and Queue<char> in the manner
 * specified in the assignment writeup.
 *
 * You can assume the input queues are empty on entry to this function.
 *
 * You can assume tree is a valid well-formed encoding tree.
 *
 * TODO: Add any additional information to this comment that is necessary to describe
 * your implementation.
 */

void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    if(tree == nullptr){
        return ;
    }

    if(tree->isLeaf()){
        treeShape.enqueue(0);
        treeLeaves.enqueue(tree->getChar());
    }


    else {
        treeShape.enqueue(1);
        flattenTree(tree->zero, treeShape, treeLeaves);
        flattenTree(tree->one, treeShape, treeLeaves);
    }

}

/**
 * Compress the input text using Huffman coding, producing as output
 * an EncodedData containing the encoded message and flattened
 * encoding tree used.
 *
 * Reports an error if the message text does not contain at least
 * two distinct characters.
 *
 * TODO: Add any additional information to this comment that is necessary to describe
 * your implementation.
 */
EncodedData compress(string messageText) {

    EncodingTreeNode* root = buildHuffmanTree(messageText);

    EncodedData data;
    flattenTree(root, data.treeShape, data.treeLeaves);
    data.messageBits = encodeText(root, messageText);

    deallocateTree(root);
    return data;
}

/* * * * * * Testing Helper Functions Below This Point * * * * * */

EncodingTreeNode* createExampleTree() {

    EncodingTreeNode* T = new EncodingTreeNode('T');
    EncodingTreeNode* R = new EncodingTreeNode('R');
    EncodingTreeNode* S = new EncodingTreeNode('S');
    EncodingTreeNode* E = new EncodingTreeNode('E');


    EncodingTreeNode* RS = new EncodingTreeNode(R, S);
    EncodingTreeNode* RSE = new EncodingTreeNode(RS, E);
    EncodingTreeNode* TRSE = new EncodingTreeNode(T, RSE);



    return TRSE;

    /* Example encoding tree used in multiple test cases:
     *                *
     *              /   \
     *             T     *
     *                  / \
     *                 *   E
     *                / \
     *               R   S
     */
    /* TODO: Implement this utility function needed for testing. */
}

void deallocateTree(EncodingTreeNode* t) {
    if(t==nullptr){
        return ;
    }
    deallocateTree(t->one);
    deallocateTree(t->zero);
    delete t;
}

bool areEqual(EncodingTreeNode* a, EncodingTreeNode* b) {
    if(a == nullptr){
        if (b == nullptr) return true;
        else return false;
    }
    if(a == b){
        return true;
    }

    return areEqual(a->one, b->one) && areEqual(a->zero, b->zero);
}

/* * * * * * Test Cases Below This Point * * * * * */

/* TODO: Write your own student tests. */


STUDENT_TEST("encodeText and decodeText: Round trip check") {
    EncodingTreeNode* tree = createExampleTree(); // Uses the example tree (T, R, S, E)

    // Encode a string using the tree
    string text = "REST";
    Queue<Bit> encoded = encodeText(tree, text);

    // Decode it back
    string decoded = decodeText(tree, encoded);
    EXPECT_EQUAL(decoded, text);
    deallocateTree(tree);
}


STUDENT_TEST("flattenTree and unflattenTree: Reconstruct tree check") {
    EncodingTreeNode* originalTree = createExampleTree();

    // 1. Flatten the original tree
    Queue<Bit> treeShape;
    Queue<char> treeLeaves;
    flattenTree(originalTree, treeShape, treeLeaves);

    // 2. Unflatten to create a new tree
    // We pass copies of the queues because unflatten destroys them
    Queue<Bit> shapeCopy = treeShape;
    Queue<char> leavesCopy = treeLeaves;
    EncodingTreeNode* reconstructedTree = unflattenTree(shapeCopy, leavesCopy);

    // 3. Compare structure
    EXPECT(areEqual(originalTree, reconstructedTree));

    deallocateTree(originalTree);
    deallocateTree(reconstructedTree);
}






/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("decodeText, small example encoding tree") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    EXPECT(tree != nullptr);

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(decodeText(tree, messageBits), "E");

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(decodeText(tree, messageBits), "SET");

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1}; // STREETS
    EXPECT_EQUAL(decodeText(tree, messageBits), "STREETS");

    deallocateTree(tree);
}

PROVIDED_TEST("unflattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  treeShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeLeaves = { 'T', 'R', 'S', 'E' };
    EncodingTreeNode* tree = unflattenTree(treeShape, treeLeaves);

    EXPECT(areEqual(tree, reference));

    deallocateTree(tree);
    deallocateTree(reference);
}

PROVIDED_TEST("decompress, small example input") {
    EncodedData data = {
        { 1, 0, 1, 1, 0, 0, 0 }, // treeShape
        { 'T', 'R', 'S', 'E' },  // treeLeaves
        { 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1 } // messageBits
    };

    EXPECT_EQUAL(decompress(data), "TRESS");
}

PROVIDED_TEST("buildHuffmanTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    EncodingTreeNode* tree = buildHuffmanTree("STREETTEST");
    EXPECT(areEqual(tree, reference));

    deallocateTree(reference);
    deallocateTree(tree);
}

PROVIDED_TEST("encodeText, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(encodeText(reference, "E"), messageBits);

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(encodeText(reference, "SET"), messageBits);

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1 }; // STREETS
    EXPECT_EQUAL(encodeText(reference, "STREETS"), messageBits);

    deallocateTree(reference);
}

PROVIDED_TEST("flattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  expectedShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> expectedLeaves = { 'T', 'R', 'S', 'E' };

    Queue<Bit>  treeShape;
    Queue<char> treeLeaves;
    flattenTree(reference, treeShape, treeLeaves);

    EXPECT_EQUAL(treeShape,  expectedShape);
    EXPECT_EQUAL(treeLeaves, expectedLeaves);

    deallocateTree(reference);
}

PROVIDED_TEST("compress, small example input") {
    EncodedData data = compress("STREETTEST");
    Queue<Bit>  treeShape   = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeChars   = { 'T', 'R', 'S', 'E' };
    Queue<Bit>  messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 1, 0 };

    EXPECT_EQUAL(data.treeShape, treeShape);
    EXPECT_EQUAL(data.treeLeaves, treeChars);
    EXPECT_EQUAL(data.messageBits, messageBits);
}

PROVIDED_TEST("Test end-to-end compress -> decompress") {
    Vector<string> inputs = {
        "HAPPY HIP HOP",
        "Nana Nana Nana Nana Nana Nana Nana Nana Batman",
        "Research is formalized curiosity. It is poking and prying with a purpose. – Zora Neale Hurston",
    };

    for (string input: inputs) {
        EncodedData data = compress(input);
        string output = decompress(data);

        EXPECT_EQUAL(input, output);
    }
}
