#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAX_WIDTH 150
#define MAX_HEIGHT 50
#define MAX_SHAPES 100
// ANSI Colors for premium visual presentation in the console
#define COLOR_RESET   "\033[0m"
#define COLOR_HEADER  "\033[96;1m"    // Bold Cyan
#define COLOR_MENU    "\033[93m"       // Yellow
#define COLOR_SUCCESS "\033[92m"       // Green
#define COLOR_ERROR   "\033[91;1m"     // Bold Red
#define COLOR_INFO    "\033[94m"       // Blue
#define COLOR_BORDER  "\033[90m"       // Dark Grey
#define COLOR_SHAPE   "\033[97;1m"     // Bold White
// Canvas Structure
typedef struct {
    int width;
    int height;
    char bg_char;
    char fg_char;
    char grid[MAX_HEIGHT][MAX_WIDTH];
} Canvas;
// Shape Type Enum
typedef enum {
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;
// Coordinate Structures
typedef struct {
    int x1, y1, x2, y2;
} Line;
typedef struct {
    int x, y, width, height;
} Rectangle;
typedef struct {
    int cx, cy, r;
} Circle;
typedef struct {
    int x1, y1, x2, y2, x3, y3;
} Triangle;
// Unified Shape Structure
typedef struct {
    int id;
    ShapeType type;
    union {
        Line line;
        Rectangle rect;
        Circle circle;
        Triangle tri;
    } data;
} Shape;
// Global States
Shape shapes[MAX_SHAPES];
int shape_count = 0;
int next_id = 1;
Canvas canvas;
// Core Canvas Functions
void clear_canvas(Canvas *c) {
    for (int y = 0; y < c->height; y++) {
        for (int x = 0; x < c->width; x++) {
            c->grid[y][x] = c->bg_char;
        }
    }
}
void set_pixel(Canvas *c, int x, int y) {
    if (x >= 0 && x < c->width && y >= 0 && y < c->height) {
        c->grid[y][x] = c->fg_char;
    }
}
void display_canvas(Canvas *c) {
    // Print top border
    printf("%s┌", COLOR_BORDER);
    for (int x = 0; x < c->width; x++) printf("─");
    printf("┐%s\n", COLOR_RESET);
    // Print rows
    for (int y = 0; y < c->height; y++) {
        printf("%s│%s", COLOR_BORDER, COLOR_RESET);
        for (int x = 0; x < c->width; x++) {
            char val = c->grid[y][x];
            if (val == c->fg_char) {
                printf("%s%c%s", COLOR_SHAPE, val, COLOR_RESET);
            } else {
                printf("%c", val);
            }
        }
        printf("%s│%s\n", COLOR_BORDER, COLOR_RESET);
    }
    // Print bottom border
    printf("%s└", COLOR_BORDER);
    for (int x = 0; x < c->width; x++) printf("─");
    printf("┘%s\n", COLOR_RESET);
}
// Drawing Algorithms
void draw_line(Canvas *c, int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;
    while (1) {
        set_pixel(c, x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}
void draw_rectangle(Canvas *c, int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    for (int col = x; col < x + w; col++) {
        set_pixel(c, col, y);
        set_pixel(c, col, y + h - 1);
    }
    for (int row = y; row < y + h; row++) {
        set_pixel(c, x, row);
        set_pixel(c, x + w - 1, row);
    }
}
static void draw_circle_octants(Canvas *c, int cx, int cy, int x, int y) {
    set_pixel(c, cx + x, cy + y);
    set_pixel(c, cx - x, cy + y);
    set_pixel(c, cx + x, cy - y);
    set_pixel(c, cx - x, cy - y);
    set_pixel(c, cx + y, cy + x);
    set_pixel(c, cx - y, cy + x);
    set_pixel(c, cx + y, cy - x);
    set_pixel(c, cx - y, cy - x);
}
void draw_circle(Canvas *c, int cx, int cy, int r) {
    if (r < 0) return;
    if (r == 0) {
        set_pixel(c, cx, cy);
        return;
    }
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;
    draw_circle_octants(c, cx, cy, x, y);
    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        draw_circle_octants(c, cx, cy, x, y);
    }
}
void draw_triangle(Canvas *c, int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(c, x1, y1, x2, y2);
    draw_line(c, x2, y2, x3, y3);
    draw_line(c, x3, y3, x1, y1);
}
// Shape Rendering Loop
void render_all_shapes() {
    clear_canvas(&canvas);
    for (int i = 0; i < shape_count; i++) {
        Shape *s = &shapes[i];
        switch (s->type) {
            case SHAPE_LINE:
                draw_line(&canvas, s->data.line.x1, s->data.line.y1, s->data.line.x2, s->data.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(&canvas, s->data.rect.x, s->data.rect.y, s->data.rect.width, s->data.rect.height);
                break;
            case SHAPE_CIRCLE:
                draw_circle(&canvas, s->data.circle.cx, s->data.circle.cy, s->data.circle.r);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(&canvas, s->data.tri.x1, s->data.tri.y1, s->data.tri.x2, s->data.tri.y2, s->data.tri.x3, s->data.tri.y3);
                break;
        }
    }
}
// Shape CRUD implementation
int add_shape(ShapeType type, void* data_ptr) {
    if (shape_count >= MAX_SHAPES) return -1;
    Shape s;
    s.id = next_id++;
    s.type = type;
    switch (type) {
        case SHAPE_LINE: s.data.line = *(Line*)data_ptr; break;
        case SHAPE_RECTANGLE: s.data.rect = *(Rectangle*)data_ptr; break;
        case SHAPE_CIRCLE: s.data.circle = *(Circle*)data_ptr; break;
        case SHAPE_TRIANGLE: s.data.tri = *(Triangle*)data_ptr; break;
    }
    shapes[shape_count++] = s;
    return s.id;
}
int delete_shape(int id) {
    int index = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id) {
            index = i;
            break;
        }
    }
    if (index == -1) return 0;
    for (int i = index; i < shape_count - 1; i++) {
        shapes[i] = shapes[i + 1];
    }
    shape_count--;
    return 1;
}
Shape* get_shape(int id) {
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id) {
            return &shapes[i];
        }
    }
    return NULL;
}
void get_shape_details(Shape *s, char *buffer, int buffer_len) {
    switch (s->type) {
        case SHAPE_LINE:
            snprintf(buffer, buffer_len, "Line: (%d, %d) to (%d, %d)", s->data.line.x1, s->data.line.y1, s->data.line.x2, s->data.line.y2);
            break;
        case SHAPE_RECTANGLE:
            snprintf(buffer, buffer_len, "Rectangle: Top-Left (%d, %d), Width %d, Height %d", s->data.rect.x, s->data.rect.y, s->data.rect.width, s->data.rect.height);
            break;
        case SHAPE_CIRCLE:
            snprintf(buffer, buffer_len, "Circle: Center (%d, %d), Radius %d", s->data.circle.cx, s->data.circle.cy, s->data.circle.r);
            break;
        case SHAPE_TRIANGLE:
            snprintf(buffer, buffer_len, "Triangle: Vertices (%d, %d), (%d, %d), (%d, %d)", s->data.tri.x1, s->data.tri.y1, s->data.tri.x2, s->data.tri.y2, s->data.tri.x3, s->data.tri.y3);
            break;
    }
}
// User Input Utility with defaults selection capability
int get_int_input(const char* prompt, int min_val, int max_val, int default_val, int *is_default) {
    char buffer[128];
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) continue;
        
        buffer[strcspn(buffer, "\r\n")] = '\0';
        
        if (strlen(buffer) == 0 && is_default != NULL) {
            *is_default = 1;
            return default_val;
        }
        
        char *endptr;
        long val = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0') {
            printf("%sError: Please enter a valid integer.%s\n", COLOR_ERROR, COLOR_RESET);
            continue;
        }
        if (val < min_val || val > max_val) {
            printf("%sError: Value must be in range [%d, %d].%s\n", COLOR_ERROR, min_val, max_val, COLOR_RESET);
            continue;
        }
        if (is_default != NULL) {
            *is_default = 0;
        }
        return (int)val;
    }
}
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void print_header(const char* title) {
    printf("%s==================================================\n", COLOR_HEADER);
    printf(" %-48s \n", title);
    printf("==================================================%s\n", COLOR_RESET);
}
int main() {
#ifdef _WIN32
    system(""); // Enables Virtual Terminal color processing on Windows CMD/PowerShell
#endif
    canvas.width = 60;
    canvas.height = 20;
    canvas.bg_char = '_';
    canvas.fg_char = '*';
    clear_canvas(&canvas);
    // Default Demo Shapes
    Line default_line = {2, 2, 20, 8};
    add_shape(SHAPE_LINE, &default_line);
    Rectangle default_rect = {22, 2, 12, 6};
    add_shape(SHAPE_RECTANGLE, &default_rect);
    Circle default_circle = {45, 8, 5};
    add_shape(SHAPE_CIRCLE, &default_circle);
    Triangle default_tri = {10, 12, 2, 18, 18, 18};
    add_shape(SHAPE_TRIANGLE, &default_tri);
    char message[100] = "";
    int is_success_msg = 1;
    while (1) {
        clear_screen();
        print_header("2D CHARACTER GRAPHICS EDITOR (C)");
        if (strlen(message) > 0) {
            if (is_success_msg) {
                printf("%s%s%s\n", COLOR_SUCCESS, message, COLOR_RESET);
            } else {
                printf("%s%s%s\n", COLOR_ERROR, message, COLOR_RESET);
            }
            printf("--------------------------------------------------\n");
            message[0] = '\0';
        }
        printf("%sCanvas: %dx%d | Active Shapes: %d%s\n\n", COLOR_INFO, canvas.width, canvas.height, shape_count, COLOR_RESET);
        render_all_shapes();
        display_canvas(&canvas);
        printf("\n%sMenu Options:%s\n", COLOR_MENU, COLOR_RESET);
        printf("  1. Add a Shape\n");
        printf("  2. Modify a Shape\n");
        printf("  3. Delete a Shape\n");
        printf("  4. List Active Shapes\n");
        printf("  5. Resize Canvas\n");
        printf("  6. Clear Canvas\n");
        printf("  7. Exit\n");
        int choice = get_int_input("\nSelect an option (1-7): ", 1, 7, 0, NULL);
        if (choice == 1) {
            clear_screen();
            print_header("ADD A NEW SHAPE");
            printf("1. Line\n");
            printf("2. Rectangle\n");
            printf("3. Circle\n");
            printf("4. Triangle\n");
            printf("5. Back to Main Menu\n");
            
            int shape_choice = get_int_input("\nSelect shape type (1-5): ", 1, 5, 5, NULL);
            if (shape_choice == 5) continue;
            int max_x = canvas.width - 1;
            int max_y = canvas.height - 1;
            if (shape_choice == 1) {
                printf("%s\nEnter line endpoints (X: 0-%d, Y: 0-%d)%s\n", COLOR_INFO, max_x, max_y, COLOR_RESET);
                int x1 = get_int_input("  Start X1: ", 0, max_x, 0, NULL);
                int y1 = get_int_input("  Start Y1: ", 0, max_y, 0, NULL);
                int x2 = get_int_input("  End X2:   ", 0, max_x, 0, NULL);
                int y2 = get_int_input("  End Y2:   ", 0, max_y, 0, NULL);
                Line l = {x1, y1, x2, y2};
                int id = add_shape(SHAPE_LINE, &l);
                if (id > 0) {
                    snprintf(message, sizeof(message), "Successfully added Line (ID: %d)!", id);
                    is_success_msg = 1;
                } else {
                    snprintf(message, sizeof(message), "Error: Shape limit reached!");
                    is_success_msg = 0;
                }
            } else if (shape_choice == 2) {
                printf("%s\nEnter rectangle top-left & dimensions%s\n", COLOR_INFO, COLOR_RESET);
                int x = get_int_input("  Top-Left X: ", 0, max_x, 0, NULL);
                int y = get_int_input("  Top-Left Y: ", 0, max_y, 0, NULL);
                int w = get_int_input("  Width:      ", 1, canvas.width, 1, NULL);
                int h = get_int_input("  Height:     ", 1, canvas.height, 1, NULL);
                Rectangle r = {x, y, w, h};
                int id = add_shape(SHAPE_RECTANGLE, &r);
                if (id > 0) {
                    snprintf(message, sizeof(message), "Successfully added Rectangle (ID: %d)!", id);
                    is_success_msg = 1;
                } else {
                    snprintf(message, sizeof(message), "Error: Shape limit reached!");
                    is_success_msg = 0;
                }
            } else if (shape_choice == 3) {
                printf("%s\nEnter circle center & radius%s\n", COLOR_INFO, COLOR_RESET);
                int cx = get_int_input("  Center X: ", 0, max_x, 0, NULL);
                int cy = get_int_input("  Center Y: ", 0, max_y, 0, NULL);
                int r = get_int_input("  Radius:   ", 0, MAX_WIDTH, 0, NULL);
                Circle c = {cx, cy, r};
                int id = add_shape(SHAPE_CIRCLE, &c);
                if (id > 0) {
                    snprintf(message, sizeof(message), "Successfully added Circle (ID: %d)!", id);
                    is_success_msg = 1;
                } else {
                    snprintf(message, sizeof(message), "Error: Shape limit reached!");
                    is_success_msg = 0;
                }
            } else if (shape_choice == 4) {
                printf("%s\nEnter three triangle vertices (X: 0-%d, Y: 0-%d)%s\n", COLOR_INFO, max_x, max_y, COLOR_RESET);
                int x1 = get_int_input("  Vertex 1 X1: ", 0, max_x, 0, NULL);
                int y1 = get_int_input("  Vertex 1 Y1: ", 0, max_y, 0, NULL);
                int x2 = get_int_input("  Vertex 2 X2: ", 0, max_x, 0, NULL);
                int y2 = get_int_input("  Vertex 2 Y2: ", 0, max_y, 0, NULL);
                int x3 = get_int_input("  Vertex 3 X3: ", 0, max_x, 0, NULL);
                int y3 = get_int_input("  Vertex 3 Y3: ", 0, max_y, 0, NULL);
                Triangle t = {x1, y1, x2, y2, x3, y3};
                int id = add_shape(SHAPE_TRIANGLE, &t);
                if (id > 0) {
                    snprintf(message, sizeof(message), "Successfully added Triangle (ID: %d)!", id);
                    is_success_msg = 1;
                } else {
                    snprintf(message, sizeof(message), "Error: Shape limit reached!");
                    is_success_msg = 0;
                }
            }
        } else if (choice == 2) {
            clear_screen();
            print_header("MODIFY AN EXISTING SHAPE");
            if (shape_count == 0) {
                snprintf(message, sizeof(message), "No active shapes to modify.");
                is_success_msg = 0;
                continue;
            }
            char detail_buf[128];
            for (int i = 0; i < shape_count; i++) {
                get_shape_details(&shapes[i], detail_buf, sizeof(detail_buf));
                printf("  ID %d: %s\n", shapes[i].id, detail_buf);
            }
            printf("--------------------------------------------------\n");
            int sid = get_int_input("Enter ID of the shape to modify: ", 1, next_id - 1, 0, NULL);
            Shape *s = get_shape(sid);
            if (!s) {
                snprintf(message, sizeof(message), "Shape ID %d not found.", sid);
                is_success_msg = 0;
                continue;
            }
            get_shape_details(s, detail_buf, sizeof(detail_buf));
            printf("%s\nModifying %s%s\n", COLOR_INFO, detail_buf, COLOR_RESET);
            printf("Press Enter (blank line) to keep the current value.\n\n");
            int max_x = canvas.width - 1;
            int max_y = canvas.height - 1;
            int is_def;
            if (s->type == SHAPE_LINE) {
                char p1[50], p2[50], p3[50], p4[50];
                snprintf(p1, sizeof(p1), "  New Start X1 [%d]: ", s->data.line.x1);
                int x1 = get_int_input(p1, 0, max_x, s->data.line.x1, &is_def);
                snprintf(p2, sizeof(p2), "  New Start Y1 [%d]: ", s->data.line.y1);
                int y1 = get_int_input(p2, 0, max_y, s->data.line.y1, &is_def);
                snprintf(p3, sizeof(p3), "  New End X2 [%d]: ", s->data.line.x2);
                int x2 = get_int_input(p3, 0, max_x, s->data.line.x2, &is_def);
                snprintf(p4, sizeof(p4), "  New End Y2 [%d]: ", s->data.line.y2);
                int y2 = get_int_input(p4, 0, max_y, s->data.line.y2, &is_def);
                s->data.line.x1 = x1;
                s->data.line.y1 = y1;
                s->data.line.x2 = x2;
                s->data.line.y2 = y2;
            } else if (s->type == SHAPE_RECTANGLE) {
                char p1[50], p2[50], p3[50], p4[50];
                snprintf(p1, sizeof(p1), "  New Top-Left X [%d]: ", s->data.rect.x);
                int x = get_int_input(p1, 0, max_x, s->data.rect.x, &is_def);
                snprintf(p2, sizeof(p2), "  New Top-Left Y [%d]: ", s->data.rect.y);
                int y = get_int_input(p2, 0, max_y, s->data.rect.y, &is_def);
                snprintf(p3, sizeof(p3), "  New Width [%d]: ", s->data.rect.width);
                int w = get_int_input(p3, 1, canvas.width, s->data.rect.width, &is_def);
                snprintf(p4, sizeof(p4), "  New Height [%d]: ", s->data.rect.height);
                int h = get_int_input(p4, 1, canvas.height, s->data.rect.height, &is_def);
                s->data.rect.x = x;
                s->data.rect.y = y;
                s->data.rect.width = w;
                s->data.rect.height = h;
            } else if (s->type == SHAPE_CIRCLE) {
                char p1[50], p2[50], p3[50];
                snprintf(p1, sizeof(p1), "  New Center CX [%d]: ", s->data.circle.cx);
                int cx = get_int_input(p1, 0, max_x, s->data.circle.cx, &is_def);
                snprintf(p2, sizeof(p2), "  New Center CY [%d]: ", s->data.circle.cy);
                int cy = get_int_input(p2, 0, max_y, s->data.circle.cy, &is_def);
                snprintf(p3, sizeof(p3), "  New Radius [%d]: ", s->data.circle.r);
                int r = get_int_input(p3, 0, MAX_WIDTH, s->data.circle.r, &is_def);
                s->data.circle.cx = cx;
                s->data.circle.cy = cy;
                s->data.circle.r = r;
            } else if (s->type == SHAPE_TRIANGLE) {
                char p1[50], p2[50], p3[50], p4[50], p5[50], p6[50];
                snprintf(p1, sizeof(p1), "  New Vertex 1 X1 [%d]: ", s->data.tri.x1);
                int x1 = get_int_input(p1, 0, max_x, s->data.tri.x1, &is_def);
                snprintf(p2, sizeof(p2), "  New Vertex 1 Y1 [%d]: ", s->data.tri.y1);
                int y1 = get_int_input(p2, 0, max_y, s->data.tri.y1, &is_def);
                snprintf(p3, sizeof(p3), "  New Vertex 2 X2 [%d]: ", s->data.tri.x2);
                int x2 = get_int_input(p3, 0, max_x, s->data.tri.x2, &is_def);
                snprintf(p4, sizeof(p4), "  New Vertex 2 Y2 [%d]: ", s->data.tri.y2);
                int y2 = get_int_input(p4, 0, max_y, s->data.tri.y2, &is_def);
                snprintf(p5, sizeof(p5), "  New Vertex 3 X3 [%d]: ", s->data.tri.x3);
                int x3 = get_int_input(p5, 0, max_x, s->data.tri.x3, &is_def);
                snprintf(p6, sizeof(p6), "  New Vertex 3 Y3 [%d]: ", s->data.tri.y3);
                int y3 = get_int_input(p6, 0, max_y, s->data.tri.y3, &is_def);
                s->data.tri.x1 = x1;
                s->data.tri.y1 = y1;
                s->data.tri.x2 = x2;
                s->data.tri.y2 = y2;
                s->data.tri.x3 = x3;
                s->data.tri.y3 = y3;
            }
            snprintf(message, sizeof(message), "Successfully modified shape ID %d!", sid);
            is_success_msg = 1;
        } else if (choice == 3) {
            clear_screen();
            print_header("DELETE A SHAPE");
            if (shape_count == 0) {
                snprintf(message, sizeof(message), "No active shapes to delete.");
                is_success_msg = 0;
                continue;
            }
            char detail_buf[128];
            for (int i = 0; i < shape_count; i++) {
                get_shape_details(&shapes[i], detail_buf, sizeof(detail_buf));
                printf("  ID %d: %s\n", shapes[i].id, detail_buf);
            }
            printf("--------------------------------------------------\n");
            int sid = get_int_input("Enter ID of shape to delete: ", 1, next_id - 1, 0, NULL);
            if (delete_shape(sid)) {
                snprintf(message, sizeof(message), "Successfully deleted shape ID %d.", sid);
                is_success_msg = 1;
            } else {
                snprintf(message, sizeof(message), "Shape ID %d not found.", sid);
                is_success_msg = 0;
            }
        } else if (choice == 4) {
            clear_screen();
            print_header("LIST ACTIVE SHAPES");
            if (shape_count == 0) {
                printf("  No active shapes on canvas.\n");
            } else {
                char detail_buf[128];
                for (int i = 0; i < shape_count; i++) {
                    get_shape_details(&shapes[i], detail_buf, sizeof(detail_buf));
                    printf("  ID %d: %s\n", shapes[i].id, detail_buf);
                }
            }
            printf("\nPress Enter to return to main menu...");
            char temp[10];
            fgets(temp, sizeof(temp), stdin);
        } else if (choice == 5) {
            clear_screen();
            print_header("RESIZE CANVAS");
            printf("Current canvas dimensions: %d wide, %d high.\n\n", canvas.width, canvas.height);
            int new_w = get_int_input("Enter new width (10-150): ", 10, MAX_WIDTH, canvas.width, NULL);
            int new_h = get_int_input("Enter new height (5-50):  ", 5, MAX_HEIGHT, canvas.height, NULL);
            canvas.width = new_w;
            canvas.height = new_h;
            snprintf(message, sizeof(message), "Canvas successfully resized to %dx%d.", new_w, new_h);
            is_success_msg = 1;
        } else if (choice == 6) {
            printf("\nAre you sure you want to delete all shapes? (1=Yes, 0=No): ");
            int confirm = get_int_input("", 0, 1, 0, NULL);
            if (confirm == 1) {
                shape_count = 0;
                snprintf(message, sizeof(message), "Canvas cleared. All shapes deleted.");
                is_success_msg = 1;
            } else {
                snprintf(message, sizeof(message), "Clear action cancelled.");
                is_success_msg = 1;
            }
        } else if (choice == 7) {
            clear_screen();
            print_header("THANK YOU");
            printf("Goodbye!\n");
            break;
        }
    }
    return 0;
}
