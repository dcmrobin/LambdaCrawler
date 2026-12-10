#include "LambdaLogic.h"

std::string currentStatementString = "";
LambdaNode* rootNode = {nullptr};
std::vector<LambdaNode*> redexes;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name) {
    LambdaNode* node = new LambdaNode();
    node->type = type;
    node->name = name;

    if (type == LAMBDA_FUNCTION) {
        node->children.resize(1, nullptr);
    } else if (type == LAMBDA_APPLICATION) {
        node->children.resize(2, nullptr);
    }

    return node;
}

LambdaNode* CloneNode(LambdaNode* node) {
    if (node == nullptr) {
        return nullptr;
    }

    LambdaNode* newNode = CreateNode(node->type, node->name);
    for (LambdaNode* child : node->children) {
        newNode->children.push_back(CloneNode(child));
    }

    return newNode;
}

void FindRedexes(LambdaNode* node) {
    if (node == nullptr) {
        redexes.clear();
    }

    if (node->type == LAMBDA_APPLICATION && node->children[0]->type == LAMBDA_FUNCTION) {
        redexes.push_back(node);
    }

    for (LambdaNode* child : node->children) {
        FindRedexes(child);
    }
}

std::string ConvertNodeToString(LambdaNode* node) {
    if (node == nullptr) {
        return "";
    }

    if (node->type == LAMBDA_VARIABLE) {
        return node->name;
    } else if (node->type == LAMBDA_FUNCTION) {
        return "λ" + node->name + "." + (node->children[0] == nullptr ? "?" : ConvertNodeToString(node->children[0]));
    } else if (node->type == LAMBDA_APPLICATION) {
        return "(" +
            (node->children[0] == nullptr ? "?" :
                node->children[0]->type == LAMBDA_FUNCTION ? "(" + ConvertNodeToString(node->children[0]) + ")" : 
                    ConvertNodeToString(node->children[0])) + " " +
                    (node->children[1] == nullptr ? "?" :
                        ConvertNodeToString(node->children[1]))
            + ")";
    }

    return "";
}

void LambdaCleanup() {
    delete rootNode;
    rootNode = nullptr;
}

void TestStatement() {
    LambdaCleanup();

    LambdaNode* aNode = CreateNode(LAMBDA_APPLICATION, "");
    LambdaNode* vNode1 = CreateNode(LAMBDA_VARIABLE, "y");
    LambdaNode* fNode = CreateNode(LAMBDA_FUNCTION, "x");
    LambdaNode* vNode2 = CreateNode(LAMBDA_VARIABLE, "x");
    aNode->children[0] = fNode;
    aNode->children[1] = vNode1;
    fNode->children[0] = vNode2;
    rootNode = aNode;
    FindRedexes(rootNode);
    currentStatementString = ConvertNodeToString(rootNode);
}