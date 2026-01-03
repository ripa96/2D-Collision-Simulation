#include "event.h"
#include "flags.h"


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{

    switch (event->type)
    {
    case SDL_EVENT_QUIT:
        return SDL_APP_SUCCESS;
        break;
    
    case SDL_EVENT_KEY_DOWN:
        if (event->key.scancode == SDL_SCANCODE_W) {
            w_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_S) {
            s_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_A) {
            a_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_D) {
            d_is_pressed = true;
        }


        if (event->key.scancode == SDL_SCANCODE_UP) {
            up_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_DOWN) {
            down_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_LEFT) {
            left_is_pressed = true;
        }
        if (event->key.scancode == SDL_SCANCODE_RIGHT) {
            right_is_pressed = true;
        }

        if(event->key.scancode == SDL_SCANCODE_ESCAPE){
            return SDL_APP_SUCCESS;
        }
        break;

    case SDL_EVENT_KEY_UP:
        if (event->key.scancode == SDL_SCANCODE_W) {
            w_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_S) {
            s_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_A) {
            a_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_D) {
            d_is_pressed = false;
        }
        

        if (event->key.scancode == SDL_SCANCODE_UP) {
            up_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_DOWN) {
            down_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_LEFT) {
            left_is_pressed = false;
        }
        if (event->key.scancode == SDL_SCANCODE_RIGHT) {
            right_is_pressed = false;
        }
        break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            cursor_is_pressed = true;
            mouse.x = event->button.x;
            mouse.y = event->button.y;
            break;
    
        case SDL_EVENT_MOUSE_BUTTON_UP:
            cursor_is_pressed = false;
            break;

        case SDL_EVENT_MOUSE_MOTION:
            mouse.x = event->motion.x;
            mouse.y = event->motion.y;
            break;
        
    }

    return SDL_APP_CONTINUE;
}

