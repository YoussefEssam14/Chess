




#include "../../include/StackHelpers.h"

/**
 * @brief Initializes an empty game state stack.
 * @return NULL pointer representing an empty stack.
 */
Node* initializeStack()
{
    Node *stack = NULL;
    return stack;
}
/**
 * @brief Pushes a Game state snapshot onto the top of the stack.
 * @param stack Double pointer to the stack head.
 * @param game The Game state to push.
 * @return true on success.
 */
bool push(Node **stack,Game game)
{
    Node *temp =(Node*)malloc(sizeof(Node));
    temp->curGame = game;
    temp->nextGame = NULL;
    temp->nextGame = *stack;
    *stack = temp;
    return true;
}
/**
 * @brief Pops and returns the top Game state from the stack.
 * @param stack Double pointer to the stack head.
 * @return The popped Game state, or a zero-initialized Game if the stack is empty.
 */
Game pop(Node **stack)
{
    if(isEmptyStack(*stack))
        {
            printf("The stack is empty\n");
            return (Game){0};
        }
    Node *temp = *stack;
    *stack = (*stack)->nextGame;
    Game gm = temp->curGame;
    free(temp);
    temp =NULL;
    return gm;
}
/**
 * @brief Checks whether a stack is empty.
 * @param stack Pointer to the stack head.
 * @return true if the stack is NULL, false otherwise.
 */
bool isEmptyStack(Node *stack)
{
    if(stack == NULL)
        return true;
    return false;
}
/**
 * @brief Frees all nodes in a stack and sets the stack pointer to NULL.
 * @param stack Double pointer to the stack head.
 */
void clearStack(Node **stack)
{
    while (*stack != NULL)
    {
        Node *temp = *stack;
        *stack = (*stack)->nextGame;
        free(temp);
        temp = NULL;
    }
    
}