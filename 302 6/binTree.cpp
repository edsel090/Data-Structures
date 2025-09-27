/*
    Name: Edsel Hernandez, 5007568301, 1001, 4
    Description: we are using binary tree and huffman coding to compress a file
    this is the just the functions getting ready to be used in the main.cpp
    Input: no input
    Output: no output
*/
#include "binTree.h"
#include "string"

binTree::binTree()
{
  root = nullptr;
}


binTree::binTree(char letter, int frequency)
{
  //basically set the root to a new node
  binTreeNode* newRoot = new binTreeNode;
  //set letter to 
  newRoot->letter = letter;
  newRoot->frequency = frequency;
  newRoot->left = nullptr;
  newRoot->right = nullptr;

  root = newRoot;
}

binTree::binTree(binTree * t1, binTree * t2)
{

  //check if t1 or t2 exist
  if(t1 == nullptr || t2 == nullptr)
  {
    return;
  }
  //create a new node
  binTreeNode* newRoot = new binTreeNode;
  //set the letter of new node to '/0'
  newRoot->letter = '\0';
  //get the sum of both t1 and t2 frequencies
  int sumFrequency = t1->root->frequency + t2->root->frequency;
  //have the frequency of new node be the sum of the two
  newRoot->frequency = sumFrequency;

  //assign newNode left to t1;
  newRoot->left = t1->root;
  newRoot->right = t2->root;

  root=newRoot;
}


binTree::~binTree()
{
   destroyTree(root);
}

void binTree::destroyTree(binTreeNode * r)
{
  //base case
  if(r == nullptr){return;}
  //recursively call destroyTree on left and right
  destroyTree(r->left);
  destroyTree(r->right);
  //delete the tree
  delete r;
}

int binTree::getFrequency() const
{
  return root->frequency;
}


std::string binTree::getPrefixCode(char letter)
{
  return getPrefixCode(root,letter);
}

std::string binTree::getPrefixCode(binTreeNode * r, char letter)
{
  //base case
  if(r == nullptr){return "";}
  //check through the left side of tree
std::string left = getPrefixCode(r->left, letter);
  //if the left is not empty, than we found the letter was found somewhere on the left
  //checks if the left child exist AND if the that left child contains the matching letter
  if(!left.empty()|| r -> left && r->left->letter == letter){
    return "0" + left;
  }
  //if the right is not empty, than we found the letter was found somewhere on the left
  //checks if the right child exist AND if the that right child contains the matching letter
  std::string right = getPrefixCode(r->right, letter);
  if(!right.empty()|| r -> right && r->right->letter == letter){
    return "1" + right;
  }

  return "";
}