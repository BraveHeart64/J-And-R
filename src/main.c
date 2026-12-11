#include <stdio.h>
#include<allegro5/allegro5.h>
#include<allegro5/allegro_font.h>

struct myWindow{
    ALLEGRO_TIMER* timer;
    ALLEGRO_FONT * font;
    ALLEGRO_EVENT_QUEUE* que;
    ALLEGRO_DISPLAY *display;
    ALLEGRO_EVENT eve;
    char* gametitle;   
    int run;
    int render;
    
};

void InitWindow( struct myWindow *ptr_win){
    ptr_win-> run = 1;
    ptr_win->render = 1;
    ptr_win->timer = al_create_timer(1.0/60.0);
    ptr_win->que = al_create_event_queue();
    ptr_win->font = al_create_builtin_font(); // will replace with a font in the future
    ptr_win->display = al_create_display(500,480);
}

int main(void)
{
    printf("%s","Hello from AmoreIDEInternal C!\n");
    al_init();
    al_install_keyboard();
    al_install_mouse();
    al_install_joystick();

    struct myWindow* win;
    win = malloc(sizeof(struct myWindow));
    win->gametitle ="Ryan's Adventure";
    al_set_new_window_title(win->gametitle);
    InitWindow(win);
    al_register_event_source(win->que, al_get_keyboard_event_source());
    al_register_event_source(win->que, al_get_display_event_source(win->display));
    al_register_event_source(win->que, al_get_timer_event_source(win->timer));

    al_start_timer(win->timer);
    while(win->run == 1){
        al_wait_for_event(win->que, &win->eve);
        switch(win->eve.type){
            
            case ALLEGRO_EVENT_TIMER:
                win->render = 1;
            break;
            case ALLEGRO_EVENT_KEY_DOWN:

            break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                win->run = 0;
            break;            
        }
    
        if(win->render && al_is_event_queue_empty(win->que)){
            al_clear_to_color(al_map_rgb(0,0,0));
            
            al_flip_display();
            win->render = 0;
        }

    }
    
    al_destroy_font(win->font);
    al_destroy_display(win->display);
    al_destroy_timer(win->timer);
    al_destroy_event_queue(win->que); 
    free(win);

    return 0;
}