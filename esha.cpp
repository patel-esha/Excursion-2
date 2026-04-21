#include <iostream>
#include <string>
#include <unordered_map> // using map instead of vector bc map allows nodes["name"] instead of using for loop to search thru for vector
#include <fstream>
#include <sstream>
using namespace std;
// STEP 1: I need to parse the netlist file, so read and build the tree. Each node of the tree should have type ie AND/OR/NOT/INPUT/OUTPUT and signal names


struct Node
{
  string _signalName;
  string _gateType;
  string _input1;
  string _input2;
  int _minCost;

  Node()
  {
    _minCost = -1;
  }
};

unordered_map<string, Node> nodesMap; // uses insert to add, string = name, Node = Node OR nodesMap[string] = Node;
string outputSignal;

void parseNetlist(string fileName)
{
  fstream file(fileName, ios::in);

  if (!file.is_open())
  {
    cerr << "Error opening file." << endl;
    return;
  }

  string s;
  while (getline(file, s))
  {
    istringstream iss(s); // istringstream helps tokenize
    string token1;
    string token2;
    string token3;
    string token4;
    string token5;
    iss >> token1 >> token2;
    if (token2 == "INPUT")
    {
      Node node;
      node._signalName = token1;
      node._gateType = "INPUT";
      nodesMap.insert({node._signalName, node});

    }
    else if (token2 == "OUTPUT")
    {
      outputSignal = token1;
    }
    else if (token2 == "=")
    {
      iss >> token3 >> token4;
      Node node;
      node._signalName = token1;

      if (token3 == "AND" || token3 == "OR" || token3 == "NOT")
      {
        node._gateType = token3;
        node._input1 = token4;
        if (iss >> token5)
        {
          node._input2 = token5;
        }
      }
      else
      {
        node._gateType = "CONNECTION";
        node._input1 = token3;
      }
      nodesMap.insert({node._signalName, node});
    }
  }
}

int calculateMinCost(string signalName)
{
  if (nodesMap.find(signalName) == nodesMap.end())
  {
    return 0;
  }

  Node &node = nodesMap[signalName];
  if (node._minCost != -1)
  {
    return node._minCost;
  }

  if (node._gateType == "INPUT") // cost = 0 (INPUT)
  {
    // cost is 0 therefore i do not recurse
    node._minCost = 0;
  }
  else if (node._gateType == "AND") // cost = 4 (AND2)
  {
    int left = calculateMinCost(node._input1);
    int right = calculateMinCost(node._input2);

    int and2Cost = 4 + left + right;
    int nandNotCost = 3 + 2 + left + right;

    node._minCost = min(and2Cost, nandNotCost);
  }
  else if (node._gateType == "OR") // cost = 4 (OR2)
  {
    int left = calculateMinCost(node._input1);
    int right = calculateMinCost(node._input2);

    int or2Cost = 4 + left + right;
    int nandDeMorganCost = 3 + (2 + left) + (2 + right);
    int norNotCost = 6 + 2 + left + right;

    node._minCost = min(or2Cost, min(nandDeMorganCost, norNotCost));
    // making the cost effective decision requires combining gates ie one NOT + one OR can be reduced to NOR
  }
  else if (node._gateType == "NOT") // cost = 2 (NOT) NOT is not NOT2 therefore only 1 input
  {
    int childCost = calculateMinCost(node._input1);
    node._minCost = 2 + childCost;
    // making the cost effective decision requires combining gates ie one NOT + one AND can be reduced to NAND
    Node childNode = nodesMap[node._input1];
    string childType = childNode._gateType;

    int reducedCost = 0;
    if (childType == "AND")
    {
      int left = calculateMinCost(childNode._input1);
      int right = calculateMinCost(childNode._input2);
      reducedCost = 3 + left + right;
      node._minCost = min(reducedCost, node._minCost);
    }
    else if (childType == "OR")
    {
      int left = calculateMinCost(childNode._input1);
      int right = calculateMinCost(childNode._input2);
      reducedCost = 6 + left + right;
      node._minCost = min(reducedCost, node._minCost);
      // AOI22 = NOT(OR(AND(P,Q), AND(R,S)))


      // AOI21 = NOT(OR(AND(A, B), C))
      Node grandChild1Node = nodesMap[childNode._input1];
      Node grandChild2Node = nodesMap[childNode._input2];

      string grandChild1NodeType = grandChild1Node._gateType;
      string grandChild2NodeType = grandChild2Node._gateType;

    // STEP 2: Convert to a NAND/NOT tree using Demorgan's laws: AND/OR/NOT -> NAND/NOT
      // ie NOT a = NOT
      // ie a AND b = NOT(a NAND b)
      // a OR b = (NOT a)NAND(NOT b)

      if (grandChild1NodeType == "AND" && grandChild2NodeType == "AND")
      {
        reducedCost = 7 + calculateMinCost(grandChild1Node._input1) + calculateMinCost(grandChild1Node._input2) + calculateMinCost(grandChild2Node._input1) + calculateMinCost(grandChild2Node._input2);
        node._minCost = min(reducedCost, node._minCost);
      }
      else if (grandChild1NodeType == "AND")
      {
        reducedCost = 7 + calculateMinCost(grandChild1Node._input1) + calculateMinCost(grandChild1Node._input2) + calculateMinCost(childNode._input2);
        node._minCost = min(reducedCost, node._minCost);
      }
      else if (grandChild2NodeType == "AND")
      {
        reducedCost = 7 + calculateMinCost(grandChild2Node._input1) + calculateMinCost(grandChild2Node._input2) + calculateMinCost(childNode._input1);
        node._minCost = min(reducedCost, node._minCost);
      }

    }

  }
  else if (node._gateType == "CONNECTION")
  {
    node._minCost = calculateMinCost(node._input1);
  }
  return node._minCost;

}

int main()
{
  parseNetlist("input.txt");
  int output = calculateMinCost(outputSignal);

  ofstream fileName("output.txt");
  if (fileName.is_open())
  {
    fileName << output;
    fileName.close();
  }
}

// STEP 3: find the minimum cost going from bottom to the top