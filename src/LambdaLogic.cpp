#include "LambdaLogic.h"

std::string currentStatementString = "";
LambdaNode* rootNode = {nullptr};

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name) {
    LambdaNode* node = new LambdaNode();
    node->type = type;
    node->name = name;
    return node;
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
        return "(" + (node->children[0] == nullptr ? "?" : ConvertNodeToString(node->children[0])) + " " + (node->children[1] == nullptr ? "?" : ConvertNodeToString(node->children[1])) + ")";
    }

    return "";
}

void Cleanup() {
    delete rootNode;
    rootNode = nullptr;
}