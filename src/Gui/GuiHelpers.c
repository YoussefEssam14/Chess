


#include "../../include/GuiHelpers.h"
#include <stdbool.h>

// Global cache for dynamic dimensions (updated from GameModeGui)
extern int g_squareSize;
extern int g_boardOffset;

/**
 * @brief Retrieves the current window width and height from the SDL renderer's window.
 * @param renderer Active SDL_Renderer pointer.
 * @param width Output pointer for window width.
 * @param height Output pointer for window height.
 */
void getWindowDimensions(SDL_Renderer *renderer, int *width, int *height) {
    SDL_Window *window = SDL_RenderGetWindow(renderer);
    if (window) {
        SDL_GetWindowSize(window, width, height);
    }
}

/**
 * @brief Returns the current cached board square size in pixels.
 * @return Square size in pixels.
 */
int getSquareSize() {
    return g_squareSize;
}

/**
 * @brief Returns the current cached board offset from the window edge in pixels.
 * @return Board offset in pixels.
 */
int getBoardOffset() {
    return g_boardOffset;
}

/**
 * @brief Loads an image file into an alpha-blended SDL_Texture.
 * @param file Path to the image file.
 * @param renderer Target SDL_Renderer pointer.
 * @return Newly created SDL_Texture pointer, or NULL on failure.
 */
SDL_Texture *loadtexture(const char *file, SDL_Renderer *renderer)
{
    SDL_Surface *surface = IMG_Load(file);
    if (!surface)
    {
        SDL_Log("Unable to load image %s! SDL_image Error: %s\n", file, IMG_GetError());
        return NULL;
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture)
    {
        SDL_Log("Unable to create texture from %s! SDL Error: %s\n", file, SDL_GetError());
        return NULL;
    }
    
    //  Enable alpha blending for transparency
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    
    return texture;
}
/**
 * @brief Checks whether a mouse coordinate lies within a button's bounding rectangle.
 * @param mx Mouse x-coordinate.
 * @param my Mouse y-coordinate.
 * @param b Button struct containing the target SDL_Rect.
 * @return true if the point is inside the button rectangle, false otherwise.
 */
bool isButtonClicked(int mx,int my,Button b)
{
    if(mx >= b.rect.x && mx <= b.rect.x + b.rect.w &&
       my >= b.rect.y && my <= b.rect.y + b.rect.h)
        return true;  
              
    return false;   
}
/**
 * @brief Displays a confirmation message box asking if the user wants to quit.
 * @param window Parent SDL_Window pointer.
 * @return 1 if Yes, 2 if No.
 */
int showExitConfirm(SDL_Window *window)
{
    const SDL_MessageBoxButtonData buttons[] = {
        { 0, 1, "Yes" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 2, "No" }
    };

    const SDL_MessageBoxData data = {
        SDL_MESSAGEBOX_WARNING,
        window,
        "Exit Game",
        "Are you sure you want to quit?",
        SDL_arraysize(buttons),
        buttons,
        NULL
    };

    int id;
    SDL_ShowMessageBox(&data, &id);
    return id; // 1 = yes, 2 = no
}
/**
 * @brief Displays a modal dialog allowing the user to pick one of 8 save/load slots.
 * @param window Parent SDL_Window pointer.
 * @param text Title text for the message box.
 * @return Selected slot number (1-8), or 0 if cancelled.
 */
int showSaveSlotDialog(SDL_Window *window,char *text)
{
    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Game 1" },
        { 0, 2, "Game 2" },
        { 0, 3, "Game 3" },
        { 0, 4, "Game 4" },
        { 0, 5, "Game 5" },
         { 0, 6, "Game 6" },
        { 0, 7, "Game 7" },
        { 0, 8, "Game 8" }
    };

    const SDL_MessageBoxData data = {
        SDL_MESSAGEBOX_INFORMATION,
        window,
        text,
        "Choose a Game slot:",
        SDL_arraysize(buttons),
        buttons,
        NULL
    };

    int buttonid = 0;
    SDL_ShowMessageBox(&data, &buttonid);
    return buttonid; // 1-8 or 0 if closed
}

/**
 * @brief Displays a warning message dialog with an OK button.
 * @param window Parent SDL_Window pointer.
 * @param title Dialog window title.
 * @param message Dialog body text.
 */
void showMessageDialog(SDL_Window *window, const char *title, const char *message)
{
    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "OK" }
    };

    const SDL_MessageBoxData data = {
        SDL_MESSAGEBOX_WARNING,
        window,
        title,
        message,
        SDL_arraysize(buttons),
        buttons,
        NULL
    };

    int buttonid = 0;
    SDL_ShowMessageBox(&data, &buttonid);
}

/**
 * @brief Displays an informational message box attached to the parent window.
 * @param window Parent SDL_Window pointer.
 * @param title Message box title.
 * @param message Message box body text.
 */
void showGameMessage(SDL_Window *window, const char *title, const char *message)
{
    // Display a simple message box attached to the existing window
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_INFORMATION, // type: info
        title,                      // title
        message,                    // message content
        window                      // parent window
    );
}

/**
 * @brief Briefly highlights a clicked button with a translucent cyan overlay.
 * @param renderer Active SDL_Renderer pointer.
 * @param cButton Button whose rectangle should be highlighted.
 */
void highlightClickedButton(SDL_Renderer *renderer,Button cButton)
{
    SDL_Color c = (SDL_Color){.r = 50 , .g = 245 , .b = 245 , .a = 255 *0.50};
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer,c.r,c.g,c.b,c.a);
    SDL_RenderFillRect(renderer,&cButton.rect);
    SDL_RenderPresent(renderer);
    SDL_Delay(150); //To show the effect

}
/**
 * @brief Plays a loaded SDL_mixer sound chunk once on the first free channel.
 * @param sEffect Pointer to the Mix_Chunk sound effect.
 */
void playSoundEffect(Mix_Chunk *sEffect)
{
    if (sEffect == NULL) {
        printf("Failed to load sound effect! SDL_mixer Error: %s\n", Mix_GetError());
        return ;
    }
    Mix_PlayChannel(-1, sEffect, 0);
}