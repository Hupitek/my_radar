#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "func_my_radar.h"
#include "macro.h"
#include "return_macro.h"
#include "struct.h"

void manage_colision(plane_t *p1, plane_t *p2, tower_t *towers, my_radar_t *r);
void aply_movement(plane_t *plane, my_clock_t *clock);

static
void quiet(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static
char *quiet_input(char *text)
{
    FILE *file = tmpfile();

    fputs(text, file);
    fflush(file);
    dup2(fileno(file), 0);
    return "/dev/stdin";
}

static
my_radar_t make_radar(char *script)
{
    my_radar_t radar = {0};

    init_csfml(&radar);
    read_file(quiet_input(script), &radar);
    return radar;
}

static
sfRectangleShape *make_rect(float x, float y, float width, float height)
{
    sfRectangleShape *rect = sfRectangleShape_create();

    sfRectangleShape_setPosition(rect, (sfVector2f){x, y});
    sfRectangleShape_setSize(rect, (sfVector2f){width, height});
    return rect;
}

static
sfCircleShape *make_circle(float x, float y, float radius)
{
    sfCircleShape *circle = sfCircleShape_create();

    sfCircleShape_setPosition(circle, (sfVector2f){x, y});
    sfCircleShape_setRadius(circle, radius);
    return circle;
}

Test(hash_algo, zero)
{
    cr_assert_eq(hash_algo(0, 0), 0);
}

Test(hash_algo, only_x)
{
    cr_assert_eq(hash_algo(1, 0), PRIME_NB_1 % NB_GRID);
}

Test(hash_algo, only_y)
{
    cr_assert_eq(hash_algo(0, 1), PRIME_NB_2 % NB_GRID);
}

Test(hash_algo, stays_in_grid)
{
    cr_assert(hash_algo(12, 17) < NB_GRID);
}

Test(hash_algo, same_input_same_result)
{
    cr_assert_eq(hash_algo(5, 9), hash_algo(5, 9));
}

Test(manage_display, on_to_off)
{
    my_radar_t radar = {0};

    radar.display = ON;
    manage_display(&radar);
    cr_assert_eq(radar.display, OFF);
}

Test(manage_display, off_to_on)
{
    my_radar_t radar = {0};

    radar.display = OFF;
    manage_display(&radar);
    cr_assert_eq(radar.display, ON);
}

Test(manage_display, does_not_change_hitbox)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    manage_display(&radar);
    cr_assert_eq(radar.hitbox, OFF);
}

Test(manage_hitbox, on_to_off)
{
    my_radar_t radar = {0};

    radar.hitbox = ON;
    manage_hitbox(&radar);
    cr_assert_eq(radar.hitbox, OFF);
}

Test(manage_hitbox, off_to_on)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    manage_hitbox(&radar);
    cr_assert_eq(radar.hitbox, ON);
}

Test(manage_hitbox, twice_goes_back)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    manage_hitbox(&radar);
    manage_hitbox(&radar);
    cr_assert_eq(radar.hitbox, OFF);
}

Test(analyse_events_game, key_l)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    radar.window.event.type = sfEvtKeyPressed;
    radar.window.event.key.scancode = sfScanL;
    analyse_events_game(&radar);
    cr_assert_eq(radar.hitbox, ON);
    cr_assert_eq(radar.display, ON);
}

Test(analyse_events_game, key_s)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    radar.window.event.type = sfEvtKeyPressed;
    radar.window.event.key.scancode = sfScanS;
    analyse_events_game(&radar);
    cr_assert_eq(radar.display, OFF);
    cr_assert_eq(radar.hitbox, OFF);
}

Test(analyse_events_game, other_key)
{
    my_radar_t radar = {0};

    radar.window.event.type = sfEvtKeyPressed;
    radar.window.event.key.scancode = sfScanA;
    analyse_events_game(&radar);
    cr_assert_eq(radar.display, ON);
    cr_assert_eq(radar.hitbox, ON);
}

Test(analyse_events_game, close, .init = quiet)
{
    my_radar_t radar = make_radar("");

    radar.window.event.type = sfEvtClosed;
    analyse_events_game(&radar);
    cr_assert_not(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(colision_rectangle, overlap)
{
    sfRectangleShape *r1 = make_rect(0, 0, 20, 20);
    sfRectangleShape *r2 = make_rect(10, 10, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 1);
}

Test(colision_rectangle, same_position)
{
    sfRectangleShape *r1 = make_rect(50, 50, 20, 20);
    sfRectangleShape *r2 = make_rect(50, 50, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 1);
}

Test(colision_rectangle, far)
{
    sfRectangleShape *r1 = make_rect(0, 0, 20, 20);
    sfRectangleShape *r2 = make_rect(100, 100, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 0);
}

Test(colision_rectangle, only_x)
{
    sfRectangleShape *r1 = make_rect(0, 0, 20, 20);
    sfRectangleShape *r2 = make_rect(10, 100, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 0);
}

Test(colision_rectangle, only_y)
{
    sfRectangleShape *r1 = make_rect(0, 0, 20, 20);
    sfRectangleShape *r2 = make_rect(100, 10, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 0);
}

Test(colision_rectangle, touching_edges)
{
    sfRectangleShape *r1 = make_rect(0, 0, 20, 20);
    sfRectangleShape *r2 = make_rect(20, 0, 20, 20);

    cr_assert_eq(colision_rectangle(r1, r2), 0);
}

Test(colision_circle_rectangle, inside)
{
    sfRectangleShape *rect = make_rect(40, 40, 20, 20);
    sfCircleShape *circle = make_circle(0, 0, 50);

    cr_assert_eq(colision_circle_rectangle(rect, circle), 1);
}

Test(colision_circle_rectangle, outside)
{
    sfRectangleShape *rect = make_rect(500, 500, 20, 20);
    sfCircleShape *circle = make_circle(0, 0, 50);

    cr_assert_eq(colision_circle_rectangle(rect, circle), 0);
}

Test(colision_circle_rectangle, center_on_border)
{
    sfRectangleShape *rect = make_rect(90, 40, 20, 20);
    sfCircleShape *circle = make_circle(0, 0, 50);

    cr_assert_eq(colision_circle_rectangle(rect, circle), 1);
}

Test(manage_colision, planes_destroyed, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 105 105 900 900 5 0\n");
    plane_t *planes = radar.plane_array;

    manage_colision(&planes[0], &planes[1], radar.tower_array, &radar);
    cr_assert_eq(planes[0].state, DESTROY);
    cr_assert_eq(planes[1].state, DESTROY);
}

Test(manage_colision, planes_far, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 800 800 900 900 5 0\n");
    plane_t *planes = radar.plane_array;

    manage_colision(&planes[0], &planes[1], radar.tower_array, &radar);
    cr_assert_eq(planes[0].state, OPERATIONAL);
    cr_assert_eq(planes[1].state, OPERATIONAL);
}

Test(manage_colision, first_plane_destroyed)
{
    my_radar_t radar = {0};
    plane_t p1 = {0};
    plane_t p2 = {0};

    p1.state = DESTROY;
    p2.state = OPERATIONAL;
    manage_colision(&p1, &p2, NULL, &radar);
    cr_assert_eq(p2.state, OPERATIONAL);
}

Test(manage_colision, second_plane_destroyed)
{
    my_radar_t radar = {0};
    plane_t p1 = {0};
    plane_t p2 = {0};

    p1.state = OPERATIONAL;
    p2.state = DESTROY;
    manage_colision(&p1, &p2, NULL, &radar);
    cr_assert_eq(p1.state, OPERATIONAL);
}

Test(manage_colision, not_taken_off)
{
    my_radar_t radar = {0};
    plane_t p1 = {0};
    plane_t p2 = {0};

    p1.state = OPERATIONAL;
    p2.state = OPERATIONAL;
    p2.delay = 10;
    manage_colision(&p1, &p2, NULL, &radar);
    cr_assert_eq(p1.state, OPERATIONAL);
    cr_assert_eq(p2.state, OPERATIONAL);
}

Test(manage_colision, first_plane_in_tower, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 105 105 900 900 5 0\nT 100 100 50\n");
    plane_t *planes = radar.plane_array;

    manage_colision(&planes[0], &planes[1], radar.tower_array, &radar);
    cr_assert_eq(planes[0].state, OPERATIONAL);
    cr_assert_eq(planes[1].state, OPERATIONAL);
}

Test(manage_colision, second_plane_in_tower, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 115 115 900 900 5 0\nT 115 115 10\n");
    plane_t *planes = radar.plane_array;

    manage_colision(&planes[0], &planes[1], radar.tower_array, &radar);
    cr_assert_eq(planes[0].state, OPERATIONAL);
    cr_assert_eq(planes[1].state, OPERATIONAL);
}

Test(naive_check, no_plane, .init = quiet)
{
    my_radar_t radar = make_radar("");

    naive_check(&radar);
    cr_assert_null(radar.plane_array[0].sprite);
}

Test(naive_check, one_plane, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n");

    naive_check(&radar);
    cr_assert_eq(radar.plane_array[0].state, OPERATIONAL);
}

Test(naive_check, two_of_three_collide, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 800 800 900 900 5 0\nA 105 105 900 900 5 0\n");

    naive_check(&radar);
    cr_assert_eq(radar.plane_array[0].state, DESTROY);
    cr_assert_eq(radar.plane_array[1].state, OPERATIONAL);
    cr_assert_eq(radar.plane_array[2].state, DESTROY);
}

Test(aply_movement, moves_plane, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 100 10 0\n");
    plane_t *plane = &radar.plane_array[0];

    radar.clock.delta_time = 1;
    aply_movement(plane, &radar.clock);
    cr_assert_eq(sfSprite_getPosition(plane->sprite).x, 110);
    cr_assert_eq(sfSprite_getPosition(plane->sprite).y, 100);
}

Test(aply_movement, hitbox_follows, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 100 500 10 0\n");
    plane_t *plane = &radar.plane_array[0];

    radar.clock.delta_time = 2;
    aply_movement(plane, &radar.clock);
    cr_assert_eq(sfRectangleShape_getPosition(plane->hitbox).x, 100);
    cr_assert_eq(sfRectangleShape_getPosition(plane->hitbox).y, 120);
}

Test(aply_movement, arrived, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 105 105 10 0\n");

    aply_movement(&radar.plane_array[0], &radar.clock);
    cr_assert_eq(radar.plane_array[0].state, DESTROY);
}

Test(aply_movement, destroyed_plane)
{
    plane_t plane = {0};
    my_clock_t clock = {0};

    plane.state = DESTROY;
    aply_movement(&plane, &clock);
    cr_assert_eq(plane.state, DESTROY);
}

Test(move_plane, no_plane, .init = quiet)
{
    my_radar_t radar = make_radar("");

    move_plane(&radar);
    cr_assert_null(radar.plane_array[0].sprite);
}

Test(move_plane, waits_for_delay, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 100 10 50\n");

    radar.clock.delta_time = 1;
    move_plane(&radar);
    cr_assert_eq(sfSprite_getPosition(radar.plane_array[0].sprite).x, 100);
}

Test(move_plane, moves_all, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 100 10 0\n"
        "A 300 300 100 300 20 0\n");

    radar.clock.delta_time = 1;
    move_plane(&radar);
    cr_assert_eq(sfSprite_getPosition(radar.plane_array[0].sprite).x, 110);
    cr_assert_eq(sfSprite_getPosition(radar.plane_array[1].sprite).x, 280);
}

Test(count_element, planes_and_towers)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("A 1 2 3 4 5 6\nT 1 2 3\nA 6 5 4 3 2 1\n");

    cr_assert_eq(count_element(path, &planes, &towers), SUCCESS_EXIT);
    cr_assert_eq(planes, 2);
    cr_assert_eq(towers, 1);
}

Test(count_element, empty_file)
{
    int planes = 0;
    int towers = 0;

    cr_assert_eq(count_element(quiet_input(""), &planes, &towers),
        SUCCESS_EXIT);
    cr_assert_eq(planes, 0);
    cr_assert_eq(towers, 0);
}

Test(count_element, missing_file, .init = quiet)
{
    int planes = 0;
    int towers = 0;

    cr_assert_eq(count_element("nothing_here", &planes, &towers), ERROR_EXIT);
}

Test(count_element, missing_file_prints_usage, .init = cr_redirect_stderr)
{
    int planes = 0;
    int towers = 0;

    count_element("nothing_here", &planes, &towers);
    cr_assert_stderr_eq_str("./my_radar: bad arguments: 0 given but 84 is "
        "required\nretry with -h\n");
}

Test(count_element, plane_missing_argument)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("A 1 2 3 4 5\n");

    cr_assert_eq(count_element(path, &planes, &towers), ERROR_EXIT);
    cr_assert_eq(planes, 0);
}

Test(count_element, plane_not_a_number)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("A 1 2 abc 4 5 6\n");

    cr_assert_eq(count_element(path, &planes, &towers), ERROR_EXIT);
}

Test(count_element, tower_too_many_arguments)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("T 1 2 3 4\n");

    cr_assert_eq(count_element(path, &planes, &towers), ERROR_EXIT);
    cr_assert_eq(towers, 0);
}

Test(count_element, tower_not_a_number)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("T 1 b 3\n");

    cr_assert_eq(count_element(path, &planes, &towers), ERROR_EXIT);
}

Test(count_element, unknown_letter)
{
    int planes = 0;
    int towers = 0;
    char *path = quiet_input("Z 1 2 3\n");

    cr_assert_eq(count_element(path, &planes, &towers), ERROR_EXIT);
}

Test(fill_array, missing_file)
{
    my_radar_t radar = {0};

    cr_assert_eq(fill_array("nothing_here", &radar), ERROR_EXIT);
}

Test(fill_array, empty_file)
{
    my_radar_t radar = {0};

    cr_assert_eq(fill_array(quiet_input(""), &radar), SUCCESS_EXIT);
}

Test(read_file, missing_file, .init = quiet)
{
    my_radar_t radar = {0};

    cr_assert_eq(read_file("nothing_here", &radar), ERROR_EXIT);
    cr_assert_null(radar.plane_array);
}

Test(read_file, bad_script)
{
    my_radar_t radar = {0};

    cr_assert_eq(read_file(quiet_input("hello\n"), &radar), ERROR_EXIT);
}

Test(read_file, empty_file)
{
    my_radar_t radar = {0};

    cr_assert_eq(read_file(quiet_input(""), &radar), SUCCESS_EXIT);
    cr_assert_null(radar.plane_array[0].sprite);
    cr_assert_null(radar.tower_array[0].sprite);
}

Test(read_file, arrays_are_filled, .init = quiet)
{
    my_radar_t radar = make_radar("A 1 2 3 4 5 6\nT 10 20 30\n");

    cr_assert_eq(radar.plane_array[0].speed, 5);
    cr_assert_eq(radar.tower_array[0].radius, 30);
    cr_assert_null(radar.plane_array[1].sprite);
}

Test(init_plane, data, .init = quiet)
{
    my_radar_t radar = make_radar("");
    plane_t plane = {0};

    init_plane(radar.plane_texture, &plane, "A 10 20 30 40 5 6\n");
    cr_assert_eq(plane.takeof.x, 10);
    cr_assert_eq(plane.arrival.y, 40);
    cr_assert_eq(plane.delay, 6);
}

Test(init_plane, state_and_sprite, .init = quiet)
{
    my_radar_t radar = make_radar("");
    plane_t plane = {0};

    init_plane(radar.plane_texture, &plane, "A 10 20 30 40 5 6\n");
    cr_assert_eq(plane.state, OPERATIONAL);
    cr_assert_not_null(plane.sprite);
    cr_assert_eq(sfSprite_getPosition(plane.sprite).x, 10);
}

Test(init_plane, movement, .init = quiet)
{
    my_radar_t radar = make_radar("");
    plane_t plane = {0};

    init_plane(radar.plane_texture, &plane, "A 100 100 100 50 5 0\n");
    cr_assert_eq(plane.movement.x, 0);
    cr_assert_eq(plane.movement.y, -1);
}

Test(init_plane, hitbox, .init = quiet)
{
    my_radar_t radar = make_radar("");
    plane_t plane = {0};

    init_plane(radar.plane_texture, &plane, "A 10 20 30 40 5 6\n");
    cr_assert_eq(sfRectangleShape_getSize(plane.hitbox).x, 20);
    cr_assert_eq(sfRectangleShape_getPosition(plane.hitbox).y, 20);
}

Test(init_tower, data, .init = quiet)
{
    my_radar_t radar = make_radar("");
    tower_t tower = {0};

    init_tower(radar.tower_texture, &tower, "T 300 400 50\n");
    cr_assert_eq(tower.position.x, 300);
    cr_assert_eq(tower.position.y, 400);
    cr_assert_eq(tower.radius, 50);
}

Test(init_tower, hitbox, .init = quiet)
{
    my_radar_t radar = make_radar("");
    tower_t tower = {0};

    init_tower(radar.tower_texture, &tower, "T 300 400 50\n");
    cr_assert_eq(sfCircleShape_getRadius(tower.hitbox), 50);
    cr_assert_eq(sfCircleShape_getPosition(tower.hitbox).x, 260);
    cr_assert_eq(sfCircleShape_getPosition(tower.hitbox).y, 360);
}

Test(init_hash_grid, size)
{
    my_radar_t radar = {0};

    cr_assert_eq(init_hash_grid(&radar), SUCCESS_EXIT);
    cr_assert_not_null(radar.hash_grid[NB_GRID - 1].area);
    cr_assert_null(radar.hash_grid[NB_GRID].area);
}

Test(init_hash_grid, first_area)
{
    my_radar_t radar = {0};

    init_hash_grid(&radar);
    cr_assert_eq(sfRectangleShape_getPosition(radar.hash_grid[0].area).x, 0);
    cr_assert_eq(sfRectangleShape_getSize(radar.hash_grid[0].area).x, 120);
}

Test(init_hash_grid, second_line)
{
    my_radar_t radar = {0};

    init_hash_grid(&radar);
    cr_assert_eq(sfRectangleShape_getPosition(radar.hash_grid[17].area).x, 120);
    cr_assert_eq(sfRectangleShape_getPosition(radar.hash_grid[17].area).y,
        67.5);
}

Test(init_csfml, window, .init = quiet)
{
    my_radar_t radar = {0};

    init_csfml(&radar);
    cr_assert_eq(radar.window.video_mode.size.x, WINDOW_WIDTH);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(init_csfml, assets, .init = quiet)
{
    my_radar_t radar = {0};

    init_csfml(&radar);
    cr_assert_not_null(radar.font);
    cr_assert_not_null(radar.plane_texture);
    cr_assert_not_null(radar.tower_texture);
}

Test(init_csfml, default_values, .init = quiet)
{
    my_radar_t radar = {0};

    init_csfml(&radar);
    cr_assert_eq(radar.hitbox, OFF);
    cr_assert_eq(radar.display, ON);
    cr_assert_eq(radar.clock.seconds, 0);
}

Test(display_usage, output, .init = cr_redirect_stderr)
{
    cr_assert_eq(display_usage(), SUCCESS_EXIT);
    cr_assert_stderr_eq_str("./my_radar: bad arguments: 0 given but 84 is "
        "required\nretry with -h\n");
}

Test(display_usage, missing_file)
{
    cr_assert_eq(chdir("/"), 0);
    cr_assert_eq(display_usage(), ERROR_EXIT);
}

Test(display_h_flag, success, .init = quiet)
{
    cr_assert_eq(display_h_flag(), SUCCESS_EXIT);
}

Test(display_h_flag, output, .init = cr_redirect_stdout)
{
    display_h_flag();
    cr_assert_stdout_eq_str("Air traffic simulation panel\n"
        "USAGE\n"
        "    ./my_radar [OPTIONS] path_to_script\n"
        "      path_to_script    The path to the script file.\n"
        "OPTIONS\n"
        "    -h                  print the usage and quit.\n"
        "USER INTERACTIONS\n"
        "    'L' key       enable/disable hitboxes and areas.\n"
        "    'S' key       enable/disable sprites.\n");
}

Test(display_h_flag, missing_file)
{
    cr_assert_eq(chdir("/"), 0);
    cr_assert_eq(display_h_flag(), ERROR_EXIT);
}

Test(draw_nb, zero, .init = quiet)
{
    my_radar_t radar = make_radar("");

    draw_nb(radar.window.wnd, radar.clock.timer, 0);
    cr_assert_str_eq(sfText_getString(radar.clock.timer), "0");
}

Test(draw_nb, many_digits, .init = quiet)
{
    my_radar_t radar = make_radar("");

    draw_nb(radar.window.wnd, radar.clock.timer, 12345);
    cr_assert_str_eq(sfText_getString(radar.clock.timer), "12345");
}

Test(draw_nb, negative_digit, .init = quiet)
{
    my_radar_t radar = make_radar("");

    draw_nb(radar.window.wnd, radar.clock.timer, -7);
    cr_assert_str_eq(sfText_getString(radar.clock.timer), "-7");
}

Test(display_planes, stays_open, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n");

    radar.hitbox = ON;
    display_planes(&radar);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_planes, waiting_plane_stays_open, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 50\n");

    display_planes(&radar);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_planes, no_plane_closes_window, .init = quiet)
{
    my_radar_t radar = make_radar("");

    display_planes(&radar);
    cr_assert_not(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_planes, all_destroyed_closes_window, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n");

    radar.plane_array[0].state = DESTROY;
    display_planes(&radar);
    cr_assert_not(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_towers, sprite_and_hitbox, .init = quiet)
{
    my_radar_t radar = make_radar("T 300 300 50\n");

    radar.hitbox = ON;
    display_towers(&radar);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_towers, everything_off, .init = quiet)
{
    my_radar_t radar = make_radar("T 300 300 50\n");

    radar.display = OFF;
    display_towers(&radar);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_hash_grid, hitbox_off)
{
    my_radar_t radar = {0};

    radar.hitbox = OFF;
    display_hash_grid(&radar);
    cr_assert_null(radar.hash_grid);
}

Test(display_hash_grid, hitbox_on, .init = quiet)
{
    my_radar_t radar = make_radar("");

    init_hash_grid(&radar);
    radar.hitbox = ON;
    display_hash_grid(&radar);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(display_game, timer, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\nT 300 300 50\n");

    radar.clock.seconds = 42.5;
    display_game(&radar);
    cr_assert_str_eq(sfText_getString(radar.clock.timer), "42");
}

Test(display_sprite, null_sprite)
{
    display_sprite(NULL, NULL);
}

Test(display_rectangle, null_rectangle)
{
    display_rectangle(NULL, NULL);
}

Test(game_menu, updates_clock, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n");

    sfSleep(sfMilliseconds(10));
    game_menu(&radar);
    cr_assert_gt(radar.clock.seconds, 0);
    cr_assert(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(game_menu, closes_after_arrival, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 105 105 5 0\n");

    game_menu(&radar);
    cr_assert_eq(radar.plane_array[0].state, DESTROY);
    game_menu(&radar);
    cr_assert_not(sfRenderWindow_isOpen(radar.window.wnd));
}

Test(destroy, null_pointers)
{
    destroy_circle(NULL);
    destroy_clock(NULL);
    destroy_planes(NULL);
    destroy_rectangle(NULL);
    destroy_sprite(NULL);
    destroy_window(NULL);
}

Test(destroy, shapes_and_clock)
{
    destroy_circle(make_circle(0, 0, 10));
    destroy_rectangle(make_rect(0, 0, 10, 10));
    destroy_clock(sfClock_create());
}

Test(destroy_planes, operational_and_destroyed, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\n"
        "A 105 105 900 900 5 0\nA 800 800 900 900 5 0\n");

    naive_check(&radar);
    destroy_planes(radar.plane_array);
}

Test(destroy_all, full_radar, .init = quiet)
{
    my_radar_t radar = make_radar("A 100 100 500 500 5 0\nT 300 300 50\n");

    destroy_all(&radar);
}

Test(free_array, empty)
{
    char **array = malloc(sizeof(char *));

    cr_assert_not_null(array);
    array[0] = NULL;
    free_array(array);
}

Test(free_array, words)
{
    char **array = malloc(sizeof(char *) * 3);

    cr_assert_not_null(array);
    array[0] = malloc(sizeof(char) * 6);
    array[1] = malloc(sizeof(char) * 6);
    array[2] = NULL;
    cr_assert_not_null(array[0]);
    cr_assert_not_null(array[1]);
    strcpy(array[0], "hello");
    strcpy(array[1], "world");
    free_array(array);
}

Test(my_radar, missing_file, .init = quiet)
{
    cr_assert_eq(my_radar("nothing_here"), ERROR_EXIT);
}

Test(my_radar, bad_script, .init = quiet)
{
    cr_assert_eq(my_radar(quiet_input("A 1 2\n")), ERROR_EXIT);
}

Test(my_radar, empty_script, .init = quiet)
{
    cr_assert_eq(my_radar(quiet_input("")), SUCCESS_EXIT);
}

Test(my_radar, plane_arrives, .init = quiet)
{
    char *path = quiet_input("A 100 100 105 105 5 0\nT 300 300 50\n");

    cr_assert_eq(my_radar(path), SUCCESS_EXIT);
}