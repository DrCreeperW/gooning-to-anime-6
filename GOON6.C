/* GOON6.C - Single-file merge for Win16 loader compatibility
 * GOONING TO ANIME 6 - Win16 / ANSI C89
 */

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define GAME_TITLE "Gooning to Anime 6"
#define GAME_VERSION "v1.0 Shareware"
#define SCREEN_W 320
#define SCREEN_H 200
#define TEX_SIZE 64
#define MAP_W 24
#define MAP_H 24
#define MAX_SPRITES 64
#define MAX_LEVELS 6

typedef unsigned char U8;
typedef signed short S16;

/* ---- Globals ---- */
static HINSTANCE hInst;
static HWND hMainWnd;
static int mouse_captured = 0;
static POINT mouse_last;
static int menu_sel = 0;
static DWORD title_t = 0;
static int levels_built = 0;

U8 far *framebuffer = NULL;
static HGLOBAL hFrameBlock = NULL;
static HPALETTE hPal = NULL;
static HGLOBAL hPalBlock = NULL;
static LOGPALETTE far *logpal = NULL;
static HGLOBAL hSpriteBlock = NULL;
static HGLOBAL hBossBlock = NULL;

U8 far palette[768];
float far zbuffer[SCREEN_W];
int far key_down[256];
int mouse_dx;
int menu_state = 0;
char far *boss_message = NULL;
int boss_message_timer = 0;

#define MS_TITLE 0
#define MS_MAIN  1
#define MS_INGAME 2
#define MS_BRIEFING 3
#define MS_ENDLEVEL 4
#define MS_GAMEOVER 5
#define MS_ENDING 6
#define MS_CREDITS 7

#define SPR_NONE 0
#define SPR_ENEMY_GUARD 20
#define SPR_ENEMY_MALLCOP 21
#define SPR_ENEMY_AGENT 22
#define SPR_ENEMY_GANG 24
#define SPR_ENEMY_CEO 26
#define SPR_PROJ_ENEMY 40

typedef struct {
    float x, y, angle;
    int health, ammo, weapon, keys;
    int vhs_count, posters, cards, figures, magazines;
    int secrets_found, kills;
} player_t;

player_t player;

typedef struct {
    float x, y, vx, vy;
    U8 type, alive, state, timer, shoot_cool;
    S16 health;
} sprite_t;

sprite_t far *sprites = NULL;
int num_sprites = 0;

typedef struct {
    const char* name;
    const char* briefing;
    const U8 far* map;
    sprite_t far* initial_sprites;
    int num_initial_sprites;
    int collectibles_required;
    float player_start_x, player_start_y, player_start_angle;
} level_t;

level_t far *levels = NULL;
int current_level = 0, level_complete = 0, game_running = 0;

static U8 far map_tiles[MAP_H * MAP_W];
int weapon_kick = 0;
static U8 far tex_wall[4][TEX_SIZE * TEX_SIZE];
static HBITMAP hFrameBmp = NULL;
static HDC hFrameDC = NULL;

static U8 far map0[MAP_H * MAP_W] = {
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,8,1,
1,0,0,0,0,0,0,0,0,1,1,1,0,0,0,2,0,0,0,0,0,0,0,1,
1,0,1,1,0,0,0,0,0,1,0,1,0,0,0,2,0,0,0,0,0,0,0,1,
1,0,1,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,1,1,0,0,1,
1,0,1,0,0,0,1,1,1,1,0,1,1,1,1,1,0,0,0,1,0,0,0,1,
1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,
1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1,
1,0,1,1,4,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,1,0,0,0,0,0,0,1,1,1,0,0,1,1,1,0,0,1,1,1,0,1,
1,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,1,0,1,
1,0,4,4,4,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,1,0,1,
1,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,
1,0,2,2,4,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,1,
1,0,2,0,0,0,0,1,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,1,
1,0,2,0,0,0,0,1,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
};

static U8 far map_dummy[MAP_H * MAP_W] = {1};
static sprite_t far spr_dummy[1];
static level_t far level_data[MAX_LEVELS];

/* ---- Sound stubs ---- */
void S_Init(HWND hwnd) { (void)hwnd; }
void S_StopMusic(void) {}
void S_PlayMusic(int level) { (void)level; }
void S_PlaySFX(int id) { (void)id; }
#define SFX_SHOOT 0
#define SFX_PICKUP 1
#define SFX_DOOR 2
#define SFX_HIT 3
#define SFX_ENEMY_DIE 4
#define SFX_ENEMY_SHOOT 5
#define SFX_BOSS_TALK 6
#define SFX_SHOTGUN 7

/* ---- Save/Load stubs ---- */
int G_SaveGame(const char *slot) { (void)slot; return 0; }
int G_LoadGame(const char *slot) { (void)slot; return 0; }

/* ---- Helpers ---- */
static U8 vga6(int r, int g, int b)
{
    if (r < 0) r = 0; if (r > 5) r = 5;
    if (g < 0) g = 0; if (g > 5) g = 5;
    if (b < 0) b = 0; if (b > 5) b = 5;
    return (U8)(r * 36 + g * 6 + b);
}

static U8 map_to_tile(int tx, int ty)
{
    if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) return 1;
    return map_tiles[ty * MAP_W + tx];
}

static void setup_sprite(sprite_t far *sp, float xp, float yp, U8 tp, S16 hp)
{
    sp->x = xp; sp->y = yp; sp->type = tp; sp->alive = 1;
    sp->health = hp; sp->state = 0; sp->timer = 0;
    sp->shoot_cool = 0; sp->vx = 0.0f; sp->vy = 0.0f;
}

/* ---- Palette ---- */
static void CreateVgaPalette(void)
{
    int i, r, g, b, c;
    hPalBlock = GlobalAlloc(GMEM_MOVEABLE, sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    logpal = (LOGPALETTE far *)GlobalLock(hPalBlock);
    logpal->palVersion = 0x300;
    logpal->palNumEntries = 256;
    for (i = 0; i < 256; i++) {
        if (i < 216) {
            c = i; b = (c % 6) * 51; c /= 6;
            g = (c % 6) * 51; c /= 6;
            r = (c % 6) * 51;
        } else { r = g = b = (i - 216) * 11; }
        logpal->palPalEntry[i].peRed = (BYTE)r;
        logpal->palPalEntry[i].peGreen = (BYTE)g;
        logpal->palPalEntry[i].peBlue = (BYTE)b;
        logpal->palPalEntry[i].peFlags = 0;
        palette[i*3+0] = (U8)r; palette[i*3+1] = (U8)g; palette[i*3+2] = (U8)b;
    }
    hPal = CreatePalette(logpal);
    GlobalUnlock(hPalBlock);
}

/* ---- Map / Level init ---- */
static void G_Init(void)
{
    int s;
    if (levels_built) return;
    levels_built = 1;
    levels = level_data;
    memset(level_data, 0, sizeof(level_data));
    memset(&player, 0, sizeof(player));

    level_data[0].name = "Episode 1: The Mall";
    level_data[0].briefing = "Infiltrate the AnimeSoft Mall.";
    level_data[0].map = map0; level_data[0].initial_sprites = spr_dummy;
    level_data[0].collectibles_required = 1;
    level_data[0].player_start_x = 2.5f; level_data[0].player_start_y = 2.5f;
    level_data[0].player_start_angle = 0.3f;
    setup_sprite(&spr_dummy[0], 5.5f, 3.5f, SPR_ENEMY_GUARD, 25);
    level_data[0].num_initial_sprites = 1;

    for (s = 1; s < 6; s++) {
        level_data[s].name = "Episode";
        level_data[s].briefing = "Fight through.";
        level_data[s].map = map_dummy; level_data[s].initial_sprites = spr_dummy;
        level_data[s].player_start_x = 2.5f; level_data[s].player_start_y = 2.5f;
        level_data[s].player_start_angle = 0.3f;
        level_data[s].num_initial_sprites = 1;
    }
    level_data[5].name = "Episode 6: The CEO";
    level_data[5].briefing = "Final showdown.";
    setup_sprite(&spr_dummy[0], 12.5f, 3.5f, SPR_ENEMY_CEO, 120);
}

/* ---- Tile / Blocking ---- */
U8 G_GetTile(int x, int y) { return map_to_tile(x, y); }

int G_IsBlocking(float x, float y)
{
    int tx = (int)x, ty = (int)y;
    U8 t = map_to_tile(tx, ty);
    if (t == 0) return 0;
    if (t >= 10 && t <= 12) {
        int need = t - 10;
        if (player.keys & (1 << need)) { map_tiles[ty*MAP_W+tx] = 0; S_PlaySFX(SFX_DOOR); return 0; }
        return 1;
    }
    return (t < 9);
}

/* ---- Line of Sight ---- */
int G_CanSee(float x0, float y0, float x1, float y1)
{
    float dx = x1-x0, dy = y1-y0;
    float dist = (float)sqrt((double)(dx*dx+dy*dy));
    int steps, i;
    if (dist < 0.1f) return 1;
    steps = (int)(dist * 8.0f); if (steps < 1) steps = 1;
    dx /= (float)steps; dy /= (float)steps;
    for (i = 0; i < steps; i++) {
        x0 += dx; y0 += dy;
        if (map_to_tile((int)x0,(int)y0) != 0 && map_to_tile((int)x0,(int)y0) < 9) return 0;
    }
    return 1;
}

/* ---- Spawn Bullet ---- */
void G_SpawnEnemyBullet(float x, float y, float angle, int damage)
{
    int i;
    for (i = 0; i < num_sprites; i++) {
        if (!sprites[i].alive) {
            sprites[i].x=x; sprites[i].y=y; sprites[i].type=SPR_PROJ_ENEMY;
            sprites[i].alive=1; sprites[i].health=(S16)damage;
            sprites[i].vx=(float)cos((double)angle)*4.8f; sprites[i].vy=(float)sin((double)angle)*4.8f;
            sprites[i].timer=45; sprites[i].shoot_cool=0; sprites[i].state=0;
            return;
        }
    }
}

/* ---- Load Level ---- */
void G_LoadLevel(int n)
{
    int i;
    if (n < 0) n = 0; if (n >= MAX_LEVELS) n = MAX_LEVELS-1;
    current_level = n;
    _fmemcpy(map_tiles, levels[n].map, MAP_H * MAP_W);
    num_sprites = levels[n].num_initial_sprites;
    _fmemcpy(sprites, levels[n].initial_sprites, sizeof(sprite_t) * (size_t)num_sprites);
    for (i = 0; i < num_sprites; i++) { sprites[i].shoot_cool = (U8)(rand()&63); sprites[i].state = 0; }
    player.x = levels[n].player_start_x; player.y = levels[n].player_start_y; player.angle = levels[n].player_start_angle;
    if (n == 0) { memset(&player, 0, sizeof(player)); player.health=100; player.ammo=50; }
    level_complete = 0; game_running = 1; S_PlayMusic(n);
}

/* ---- Weapon ---- */
static int Player_HasShotgun(void) { return (player.keys & 128) != 0; }
void G_SwitchWeapon(int w) { if (w==1 && !Player_HasShotgun()) return; player.weapon = w; }

void G_FireWeapon(void)
{
    int i, pellets; float best_dist;
    if (player.weapon == 0) {
        if (player.ammo <= 0) return; player.ammo--; S_PlaySFX(SFX_SHOOT); pellets = 1;
    } else {
        if (!Player_HasShotgun()) { player.weapon=0; G_FireWeapon(); return; }
        if (player.ammo < 2) { if (player.ammo>0){player.weapon=0;G_FireWeapon();} return; }
        player.ammo -= 2; S_PlaySFX(SFX_SHOTGUN); pellets = 5;
    }
    while (pellets-- > 0) {
        float fire_angle = player.angle; int best = -1; best_dist = 9.0f;
        for (i = 0; i < num_sprites; i++) {
            sprite_t far *sp = &sprites[i];
            float dx,dy,dist,ang,diff;
            if (!sp->alive) continue;
            if (sp->type < SPR_ENEMY_GUARD || sp->type == SPR_PROJ_ENEMY) continue;
            dx = sp->x-player.x; dy = sp->y-player.y;
            dist = (float)sqrt((double)(dx*dx+dy*dy));
            if (dist > 8.5f) continue;
            ang = (float)atan2((double)dy,(double)dx); diff = ang-fire_angle;
            while (diff > 3.14159f) diff -= 6.28318f;
            while (diff < -3.14159f) diff += 6.28318f;
            if ((float)fabs((double)diff) < 0.20f) {
                if (dist < best_dist && G_CanSee(player.x,player.y,sp->x,sp->y)) { best_dist=dist; best=i; }
            }
        }
        if (best >= 0) {
            sprite_t far *sp = &sprites[best];
            sp->health -= (S16)(player.weapon?11:20); S_PlaySFX(SFX_HIT);
            if (sp->health <= 0) { sp->alive=0; player.kills++; S_PlaySFX(SFX_ENEMY_DIE); }
        }
    }
    weapon_kick = (player.weapon?10:6);
}

/* ---- Use ---- */
void G_Use(void)
{
    float dx = (float)cos((double)player.angle)*0.8f, dy = (float)sin((double)player.angle)*0.8f;
    int tx = (int)(player.x+dx), ty = (int)(player.y+dy);
    U8 t = map_to_tile(tx,ty);
    if (t>=10 && t<=12) { int need=t-10; if (player.keys&(1<<need)){map_tiles[ty*MAP_W+tx]=0;S_PlaySFX(SFX_DOOR);} }
}

/* ---- Hurt ---- */
void G_HurtPlayer(int dmg) { player.health -= dmg; if (player.health<0) player.health=0; }

/* ---- Tick ---- */
void G_Tick(float dt)
{
    float turn_speed = 2.4f*dt, dirx, diry, mx, my; int i;
    if (key_down[VK_LEFT]) player.angle -= turn_speed;
    if (key_down[VK_RIGHT]) player.angle += turn_speed;
    player.angle += (float)(mouse_dx*0.003); mouse_dx = 0;
    dirx = (float)cos((double)player.angle); diry = (float)sin((double)player.angle);
    mx = 0; my = 0;
    if (key_down['W']) { mx+=dirx; my+=diry; }
    if (key_down['S']) { mx-=dirx; my-=diry; }
    if (key_down['A']) { mx+=diry; my-=dirx; }
    if (key_down['D']) { mx-=diry; my+=dirx; }
    if (!G_IsBlocking(player.x+mx*1.2f, player.y)) player.x += mx;
    if (!G_IsBlocking(player.x, player.y+my*1.2f)) player.y += my;
    if (key_down[VK_SPACE]) { G_FireWeapon(); key_down[VK_SPACE]=0; }
    for (i = 0; i < num_sprites; i++) {
        sprite_t far *sp = &sprites[i];
        if (!sp->alive) continue;
        if (sp->type == SPR_PROJ_ENEMY) {
            sp->x += sp->vx*dt; sp->y += sp->vy*dt;
            if (map_to_tile((int)sp->x,(int)sp->y) != 0) sp->alive = 0;
        }
    }
    if (player.health <= 0) { game_running=0; menu_state=MS_GAMEOVER; }
}

/* ---- Render Init ---- */
void R_Init(void)
{
    int x,y,t; U8 col;
    hFrameDC = CreateCompatibleDC(NULL);
    if (hFrameDC) { hFrameBmp = CreateBitmap(SCREEN_W,SCREEN_H,1,8,NULL); if (hFrameBmp) SelectObject(hFrameDC,hFrameBmp); }
    for (t=0;t<4;t++) for (y=0;y<TEX_SIZE;y++) for (x=0;x<TEX_SIZE;x++) {
        col=0;
        if (t==0){int bx=(x/8)&1^((y/8)&1);col=bx?vga6(4,3,2):vga6(3,2,2);if((x&3)==0||(y&7)==0)col=vga6(2,1,1);}
        else if (t==1){col=vga6(3,3,4);if((y%16)<2)col=vga6(2,2,3);if((x%22)<2)col=vga6(2,2,3);}
        else if (t==2){int tx=(x/12),ty=(y/12);col=((tx+ty)&1)?vga6(5,3,4):vga6(4,2,3);}
        else col=vga6(1,3,1);
        tex_wall[t][y*TEX_SIZE+x]=col;
    }
}

/* ---- Vline ---- */
static void draw_vline_textured(int x,int y0,int y1,U8 far *tex,int tex_x,int shade)
{
    int h,i; long ty=0,ty_step; U8 far *fb;
    h=y1-y0; if(h<=0||x<0||x>=SCREEN_W)return;
    if(y0<0)y0=0; if(y1>=SCREEN_H)y1=SCREEN_H-1; h=y1-y0; if(h<=0)return;
    fb=framebuffer+y0*SCREEN_W+x;
    ty_step=(long)TEX_SIZE*65536L/(h+1);
    for(i=0;i<=h;i++){
        U8 col=tex[(ty/65536L)*TEX_SIZE+tex_x];
        if(shade&&col<216&&col>=36)col-=36;
        *fb=col; fb+=SCREEN_W; ty+=ty_step;
    }
}

/* ---- Render Frame ---- */
void R_RenderFrame(void)
{
    int x;
    if (menu_state!=MS_INGAME){M_Draw(framebuffer);return;}
    {int y; for(y=0;y<SCREEN_H/2;y++)_fmemset(framebuffer+y*SCREEN_W,vga6(1,0,1),SCREEN_W);
     for(y=SCREEN_H/2;y<SCREEN_H;y++)_fmemset(framebuffer+y*SCREEN_W,vga6(1,1,1),SCREEN_W);}
    for(x=0;x<SCREEN_W;x++){
        float camera_x=2.0f*x/(float)SCREEN_W-1.0f;
        float ray_angle=(float)player.angle+(float)atan(camera_x*0.66);
        float ray_dx=(float)cos(ray_angle),ray_dy=(float)sin(ray_angle);
        int map_x=(int)player.x,map_y=(int)player.y;
        float ddx=(float)fabs(1.0/(ray_dx+1e-6)),ddy=(float)fabs(1.0/(ray_dy+1e-6));
        float sdx,sdy; int sx,sy,side=0,hit=0,tile=0;
        if(ray_dx<0){sx=-1;sdx=((float)player.x-map_x)*ddx;}else{sx=1;sdx=(map_x+1.0f-(float)player.x)*ddx;}
        if(ray_dy<0){sy=-1;sdy=((float)player.y-map_y)*ddy;}else{sy=1;sdy=(map_y+1.0f-(float)player.y)*ddy;}
        while(!hit){if(sdx<sdy){sdx+=ddx;map_x+=sx;side=0;}else{sdy+=ddy;map_y+=sy;side=1;}tile=G_GetTile(map_x,map_y);if(tile>0)hit=1;}
        {float perp=(side==0)?((map_x-player.x+(1.0f-sx)/2.0f)/(ray_dx+1e-6f)):((map_y-player.y+(1.0f-sy)/2.0f)/(ray_dy+1e-6f));
         if(perp<0.1f)perp=0.1f; zbuffer[x]=perp;
         {int lh=(int)((float)SCREEN_H/perp),ds=-lh/2+SCREEN_H/2,de=lh/2+SCREEN_H/2;
          float wx=(side==0)?player.y+perp*ray_dy:player.x+perp*ray_dx;
          wx-=(float)floor((double)wx); int tx=(int)(wx*TEX_SIZE),tid=(tile-1)&3;
          if(ds<0)ds=0;if(de>=SCREEN_H)de=SCREEN_H-1;
          draw_vline_textured(x,ds,de,tex_wall[tid],tx,side);}}
    }
    R_DrawWeapon(); R_DrawHUD();
}

/* ---- Weapon Draw ---- */
void R_DrawWeapon(void)
{
    int wx=SCREEN_W/2,wy=SCREEN_H-38-weapon_kick,x,y;
    for(y=-28;y<20;y++) for(x=-10;x<10;x++){
        int px=wx+x,py=wy+y; U8 col=0;
        if(px<0||px>=SCREEN_W||py<0||py>=SCREEN_H)continue;
        if(player.weapon==0){if(y>-25&&y<5&&x>-4&&x<4)col=vga6(2,2,2);}
        else{if(y>-30&&y<-2&&x>-5&&x<5)col=vga6(2,2,2);}
        if(col)framebuffer[py*SCREEN_W+px]=col;
    }
    if(weapon_kick>0)weapon_kick--;
}

/* ---- HUD Draw ---- */
void R_DrawHUD(void)
{
    int y; U8 c=vga6(2,1,1);
    for(y=SCREEN_H-28;y<SCREEN_H;y++)_fmemset(framebuffer+y*SCREEN_W,c,SCREEN_W);
}

/* ---- Present ---- */
void R_Present(HDC hdc)
{
    BITMAPINFO bmi; int i;
    memset(&bmi,0,sizeof(bmi));
    bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth=SCREEN_W; bmi.bmiHeader.biHeight=-SCREEN_H;
    bmi.bmiHeader.biPlanes=1; bmi.bmiHeader.biBitCount=8; bmi.bmiHeader.biCompression=BI_RGB;
    for(i=0;i<256;i++){bmi.bmiColors[i].rgbRed=palette[i*3];bmi.bmiColors[i].rgbGreen=palette[i*3+1];bmi.bmiColors[i].rgbBlue=palette[i*3+2];}
    SetDIBitsToDevice(hdc,0,0,SCREEN_W,SCREEN_H,0,0,0,SCREEN_H,framebuffer,&bmi,DIB_RGB_COLORS);
}

void R_Shutdown(void)
{
    if(hFrameDC){if(hFrameBmp)DeleteObject(hFrameBmp);DeleteDC(hFrameDC);hFrameDC=NULL;hFrameBmp=NULL;}
}

/* ---- Menu Text ---- */
static void fb_fill(U8 far*fb,U8 col){int n;for(n=0;n<SCREEN_W*SCREEN_H;n++)fb[n]=col;}
static void draw_text(U8 far*fb,int x,int y,const char*s,U8 col)
{
    int cx,cy;
    while(*s){char c=*s++;if(c=='\n'){y+=9;x-=9999;continue;}
    for(cy=0;cy<7;cy++)for(cx=0;cx<5;cx++){int px=x+cx,py=y+cy;if(px>=0&&px<SCREEN_W&&py>=0&&py<SCREEN_H)fb[py*SCREEN_W+px]=col;}
    x+=6;if(x>SCREEN_W-6){x=8;y+=9;}}
}
static void draw_text_center(U8 far*fb,int y,const char*s,U8 col)
{
    int len=lstrlen(s),x=(SCREEN_W-len*6)/2;if(x<2)x=2;draw_text(fb,x,y,s,col);
}

/* ---- Menu Draw ---- */
void M_Draw(U8 far*fb)
{
    U8 cw=215,cy=36*5+6*5+1,cr=36*5+6*1+1,cc=36*1+6*5+5,cg=36*1+6*4+1;
    if(menu_state==MS_TITLE){fb_fill(fb,7);if(title_t==0)title_t=GetTickCount();
        draw_text_center(fb,40,"GOONING TO ANIME 6",cy);draw_text_center(fb,58,"THE FUTURE OF GAMING",cw);
        draw_text_center(fb,80,"Copyright 1996 GoonSoft",cc);draw_text_center(fb,100,"Entertainment",cc);
        draw_text_center(fb,126,"THE MOST ADVANCED GAME",cw);draw_text_center(fb,138,"EVER CREATED",cw);
        draw_text_center(fb,154,"OVER 6 POLYGONS ON SCREEN",cr);draw_text_center(fb,170,"POWERED BY SIX-DIMENSIONAL",cc);
        draw_text_center(fb,180,"TECHNOLOGY",cc);draw_text_center(fb,190,"Press Any Key To Begin",cy);return;}
    if(menu_state==MS_MAIN){
        const char*items[]={"New Game","Continue","Load Game","Save Game","Options","Credits","Quit"};
        int i;fb_fill(fb,40);draw_text_center(fb,20,"GOONING TO ANIME 6",cy);draw_text_center(fb,38,"MAIN MENU",cw);
        for(i=0;i<7;i++){U8 c=(i==menu_sel)?cy:cw;draw_text_center(fb,66+i*14,items[i],c);}
        draw_text_center(fb,172,"NOW WITH 600 PERCENT MORE ANIME",cg);
        draw_text_center(fb,184,"POWERED BY SIX-DIMENSIONAL TECH",cc);return;}
    if(menu_state==MS_BRIEFING){fb_fill(fb,20);draw_text_center(fb,12,levels[current_level].name,cy);
        draw_text(fb,8,38,levels[current_level].briefing,cw);
        draw_text_center(fb,150,"Controls: WASD / Arrows Move",cc);
        draw_text_center(fb,160,"SPACE Shoot  E Use  1/2 Weapons",cc);
        draw_text_center(fb,178,"Press SPACE to start",cy);return;}
    if(menu_state==MS_INGAME){
        char buf[64],kb[16];int p,xb;int wb,bx,y0,y1;
        wsprintf(buf,"HEALTH %d  AMMO %d  %s  KILLS %d",player.health,player.ammo,player.weapon?"SHOTGUN":"PISTOL",player.kills);
        draw_text(fb,6,SCREEN_H-24,buf,cw);
        wsprintf(buf,"VHS:%d POST:%d CARD:%d FIG:%d MAG:%d",player.vhs_count,player.posters,player.cards,player.figures,player.magazines);
        draw_text(fb,6,SCREEN_H-14,buf,cc);
        if(player.keys){kb[0]='K';kb[1]='E';kb[2]='Y';kb[3]='S';kb[4]=' ';kb[5]=0;p=5;
            if(player.keys&1){kb[p++]='B';}if(player.keys&2){kb[p++]='R';}if(player.keys&4){kb[p++]='G';}kb[p]=0;draw_text(fb,250,SCREEN_H-24,kb,cy);}
        if(boss_message_timer>0&&boss_message&&boss_message[0]){
            wb=lstrlen(boss_message)*6+8;bx=(SCREEN_W-wb)/2;if(bx<0)bx=0;y0=18;y1=18+12;
            for(xb=bx;xb<bx+wb&&xb<SCREEN_W;xb++){if(y0>=0&&y0<SCREEN_H)fb[y0*SCREEN_W+xb]=cr;if(y1>=0&&y1<SCREEN_H)fb[y1*SCREEN_W+xb]=cr;}
            draw_text_center(fb,22,boss_message,cy);}return;}
    if(menu_state==MS_ENDLEVEL){char buf[64];fb_fill(fb,30);draw_text_center(fb,56,"MISSION COMPLETE!",cy);
        draw_text_center(fb,78,levels[current_level].name,cw);
        wsprintf(buf,"KILLS: %d  SECRETS: %d",player.kills,player.secrets_found);draw_text_center(fb,104,buf,cc);
        draw_text_center(fb,136,"ANIMESOFT WILL PAY FOR THIS!",cg);draw_text_center(fb,160,"Press SPACE for next mission",cw);return;}
    if(menu_state==MS_GAMEOVER){fb_fill(fb,50);draw_text_center(fb,80,"YOU HAVE BEEN DE-GOONED",cr);
        draw_text_center(fb,104,"ANIMESOFT WINS THIS ROUND",cw);draw_text_center(fb,130,"Press ESC for menu",cc);return;}
    if(menu_state==MS_ENDING){fb_fill(fb,18);draw_text_center(fb,26,"ANIME CITY LIBERATED!",cy);
        draw_text_center(fb,48,"The CEO of AnimeSoft",cw);draw_text_center(fb,60,"has been defeated.",cw);
        draw_text_center(fb,80,"The Goon Squad recovered",cc);draw_text_center(fb,92,"all the rare collectibles.",cc);
        draw_text_center(fb,114,"3 days later...",cw);draw_text_center(fb,134,"AnimeSoft reopened under",cr);
        draw_text_center(fb,146,"a different name.",cr);draw_text_center(fb,168,"THANK YOU FOR PLAYING",cy);
        draw_text_center(fb,182,"GOONING TO ANIME 7",cg);draw_text_center(fb,192,"COMING SOMEDAY - MAYBE",cw);return;}
    if(menu_state==MS_CREDITS){fb_fill(fb,10);draw_text_center(fb,12,"GOONING TO ANIME 6 CREDITS",cy);
        draw_text(fb,16,34,"Lead Technology Officer:",cw);draw_text(fb,210,34,"Dave",cc);
        draw_text(fb,16,46,"Senior Polygon Engineer:",cw);draw_text(fb,210,46,"Steve",cc);
        draw_text(fb,16,58,"Anime Logistics Manager:",cw);draw_text(fb,210,58,"Kevin",cc);
        draw_text(fb,16,70,"VP of VHS Operations:",cw);draw_text(fb,210,70,"Larry",cc);
        draw_text(fb,16,82,"Chief Innovation Director:",cw);draw_text(fb,210,82,"Bob",cc);
        draw_text(fb,16,94,"Level Design Intern:",cw);draw_text(fb,210,94,"Chad",cc);
        draw_text(fb,16,106,"Sound Blaster Operator:",cw);draw_text(fb,210,106,"Mike",cc);
        draw_text(fb,16,118,"QA Lead (Windows 3.1):",cw);draw_text(fb,210,118,"Janet",cc);
        draw_text_center(fb,138,"CEO: The Intern",cy);draw_text_center(fb,158,"THE MOST ADVANCED GAME EVER",cw);
        draw_text_center(fb,170,"OVER 6 POLYGONS ON SCREEN",cr);draw_text_center(fb,186,"GOONING TO ANIME 7 - COMING SOMEDAY",cg);return;}
}

/* ---- Menu Key ---- */
int M_KeyPress(WPARAM key)
{
    if(menu_state==MS_TITLE){menu_state=MS_MAIN;menu_sel=0;return 1;}
    if(menu_state==MS_MAIN){
        if(key==VK_UP){menu_sel=(menu_sel+6)%7;return 1;}
        if(key==VK_DOWN){menu_sel=(menu_sel+1)%7;return 1;}
        if(key==VK_RETURN||key==VK_SPACE){
            switch(menu_sel){
                case 0:current_level=0;G_LoadLevel(0);menu_state=MS_BRIEFING;break;
                case 1:G_LoadLevel(current_level);menu_state=MS_BRIEFING;break;
                case 2:G_LoadGame("1");menu_state=MS_BRIEFING;break;
                case 3:G_SaveGame("1");break;
                case 4:M_BossSay("OPTIONS: MAXIMUM ANIME = ON");break;
                case 5:menu_state=MS_CREDITS;break;
                case 6:PostQuitMessage(0);break;
            }return 1;}
        if(key==VK_ESCAPE){if(game_running)menu_state=MS_INGAME;return 1;}return 1;}
    if(menu_state==MS_BRIEFING){if(key==VK_SPACE||key==VK_RETURN){menu_state=MS_INGAME;game_running=1;}return 1;}
    if(menu_state==MS_ENDLEVEL){if(key==VK_SPACE||key==VK_RETURN){current_level++;if(current_level>=MAX_LEVELS)menu_state=MS_ENDING;else{G_LoadLevel(current_level);menu_state=MS_BRIEFING;}}return 1;}
    if(menu_state==MS_GAMEOVER){if(key==VK_ESCAPE)menu_state=MS_MAIN;return 1;}
    if(menu_state==MS_ENDING||menu_state==MS_CREDITS){menu_state=MS_MAIN;return 1;}
    return 0;
}

void M_BossSay(const char*msg){if(boss_message)lstrcpyn(boss_message,msg,127);boss_message_timer=95;}

/* ---- Window Proc ---- */
LRESULT FAR PASCAL MainWndProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
    switch(msg){
    case WM_CREATE:SetTimer(hwnd,1,28,NULL);return 0;
    case WM_TIMER:InvalidateRect(hwnd,NULL,FALSE);return 0;
    case WM_PAINT:{PAINTSTRUCT ps;HDC hdc=BeginPaint(hwnd,&ps);if(framebuffer)R_Present(hdc);EndPaint(hwnd,&ps);return 0;}
    case WM_KEYDOWN:key_down[wParam&255]=1;if(menu_state!=MS_INGAME)M_KeyPress(wParam);
        if(wParam==VK_ESCAPE){if(menu_state==MS_INGAME)menu_state=MS_MAIN;else if(menu_state==MS_MAIN)menu_state=MS_INGAME;}return 0;
    case WM_KEYUP:key_down[wParam&255]=0;return 0;
    case WM_LBUTTONDOWN:if(menu_state==MS_INGAME)G_FireWeapon();SetCapture(hwnd);mouse_captured=1;GetCursorPos(&mouse_last);ScreenToClient(hwnd,&mouse_last);return 0;
    case WM_LBUTTONUP:ReleaseCapture();mouse_captured=0;return 0;
    case WM_MOUSEMOVE:if(mouse_captured&&menu_state==MS_INGAME){POINT pt,center_pt;RECT rc;
        pt.x=LOWORD(lParam);pt.y=HIWORD(lParam);mouse_dx+=pt.x-mouse_last.x;mouse_last=pt;
        GetClientRect(hwnd,&rc);center_pt.x=(rc.right-rc.left)/2;center_pt.y=(rc.bottom-rc.top)/2;
        ClientToScreen(hwnd,&center_pt);SetCursorPos(center_pt.x,center_pt.y);GetCursorPos(&mouse_last);ScreenToClient(hwnd,&mouse_last);}return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }return DefWindowProc(hwnd,msg,wParam,lParam);
}

/* ---- WinMain ---- */
int PASCAL WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow)
{
    MSG msg;WNDCLASS wc;DWORD frame_time,last_time;float dt;(void)lpCmdLine;
    if(!hPrevInstance){wc.style=CS_OWNDC|CS_HREDRAW|CS_VREDRAW;wc.lpfnWndProc=MainWndProc;
        wc.cbClsExtra=0;wc.cbWndExtra=0;wc.hInstance=hInstance;wc.hIcon=NULL;
        wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=GetStockObject(BLACK_BRUSH);
        wc.lpszMenuName=NULL;wc.lpszClassName="GOON6CLASS";RegisterClass(&wc);}
    hInst=hInstance;
    hFrameBlock=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,(DWORD)SCREEN_W*SCREEN_H);
    framebuffer=(U8 far*)GlobalLock(hFrameBlock);
    CreateVgaPalette();
    hSpriteBlock=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,MAX_SPRITES*sizeof(sprite_t));
    sprites=(sprite_t far*)GlobalLock(hSpriteBlock);
    hBossBlock=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,128);
    boss_message=(char far*)GlobalLock(hBossBlock);
    hMainWnd=CreateWindow("GOON6CLASS",GAME_TITLE" - "GAME_VERSION,
        WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,
        SCREEN_W+8,SCREEN_H+30,NULL,NULL,hInstance,NULL);
    if(!hMainWnd)return 1;
    ShowWindow(hMainWnd,nCmdShow);UpdateWindow(hMainWnd);
    R_Init();S_Init(hMainWnd);G_Init();
    menu_state=MS_TITLE;last_time=GetTickCount();
    while(1){
        while(PeekMessage(&msg,NULL,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)goto quit;TranslateMessage(&msg);DispatchMessage(&msg);}
        frame_time=GetTickCount();dt=(float)(frame_time-last_time)/1000.0f;if(dt>0.05f)dt=0.05f;last_time=frame_time;
        if(menu_state==MS_INGAME&&game_running)G_Tick(dt);
        R_RenderFrame();InvalidateRect(hMainWnd,NULL,FALSE);UpdateWindow(hMainWnd);WaitMessage();
    }
quit:
    S_StopMusic();R_Shutdown();
    if(hPal)DeleteObject(hPal);
    if(hPalBlock){GlobalUnlock(hPalBlock);GlobalFree(hPalBlock);}
    if(boss_message)GlobalUnlock(hBossBlock);if(hBossBlock)GlobalFree(hBossBlock);
    if(sprites)GlobalUnlock(hSpriteBlock);if(hSpriteBlock)GlobalFree(hSpriteBlock);
    if(framebuffer)GlobalUnlock(hFrameBlock);if(hFrameBlock)GlobalFree(hFrameBlock);
    DestroyWindow(hMainWnd);return(int)msg.wParam;
}
