/* NTHTWARP.C: T-Warped! 2.01h for The Major BBS and Worldgroup (DOS), by Nth Degree Software, release of 1996-12-10.
 *
 * An add-on to TradeWars 2002.  Users with the sysop key get a control panel for its settings; the nightly cleanup
 * moves the StarDock, the class 0 ports, the wormhole, planets and Ferrenghi, and varies the game's limits.
 *
 * Rebuilt from NTHTWARP.DLL.  The names and comments are ours; message names come from NTHTWARP.MSG.  Remarks that
 * start with "Original:" mark behaviour that looks like a mistake and is kept as it is.  Nothing reads the variables
 * called "unused_...", and nothing calls the functions; some of the variables may be several smaller ones. */
#include "gcomm.h"
#include "majorbbs.h"
#include "nthtwarp.h"
#include "twarped.h"

#define CLEAR_SCREEN     "\x1B[0m\x1B[2J"
#define CLEAR_LINE       "\x1B[K"
#define random_sector()  (random(config.sectors-20)+11)

/* read the next line of the open text file into line[] */
#define NEXT_LINE()      for (i = 0 ; i < LINE_READ ; i++) { \
                              line[i]=0; \
                         } \
                         got_line=mdfgets(line,LINE_READ,text_file)

void EXPORT init__nthtwarp(void);
void check_activation(void);
void unused_logon(void);
void unused_logoff(void);
void unused_hangup(void);
int panel_input(void);
void panel_status(void);
void move_selection(void);
void set_color(int style);
void show_field(int number);
void select_field(int number);
int unused_global(int number);
void close_messages(void);
void move_ferrenghi(void);
void move_cursor(int row,int column);
void set_defaults(void);
int check_settings(void);
void start_saving(void);
void load_settings_file(void);
void read_line(char *text);
void read_number(int *number);
void redraw_panel(void);
void trace(char *text);
void nightly_cleanup(void);
void change_config(void);
void move_wormhole(void);
void move_class0_ports(void);
void move_stardock(void);
int find_free_sector(void);
void unused_note(int number);
void change_warp(int sector,int to,int from);
void rewarp_sectors(void);
void deploy_aliens(void);
void move_planets(void);
void write_user_log(void);
void draw_bar(int is_on,int lowest,int highest,int column,int value);
void write_no(int column);
void unused_report(void);
void end_cleanup(void);
void load_options(void);
void save_next_setting(void);
void save_switch(int is_on,char *name);
void save_number(int value,char *name);
void remove_letter(int column);
void append_user_log(void);
void note_sector(void);
void write_gossip(void);
void unused_sector(int number);
void unused_step(void);
void unused_port(int number);
void unused_planet(int number);
void format_fighters(long number);
void restore_stardock(void);
void start_log(void);
void write_log(char *text);

char unused_end[20];
int (*warps)[SECTOR_WARPS];
struct sector_map *map;
FILE *text_file;
char *got_line;
char line[LINE_SIZE];
struct port port;
int rewarped;
int wormhole;
int unused_warp[2];
int wormhole_warp[SECTOR_WARPS];       /* the warps its sector had before      */
int game_id;                           /* of the last cleanup                  */
int unused_count[2];
int unused_deployed;
int deployed;
int allow_ferrenghal;
int allow_hunters;
int allow_wanderer;
int allow_bonesmasher;
char activation[50];
char bbs_path[119];
char serial[40];
char game_path[90];
int unused_wormhole;
int allow_wormhole;
int unused_rewarp;
int rewarp_count;
int allow_rewarps;
int allow_turns;
int turns_low;
int turns_high;
int allow_colonists;
int colonists_low;
int colonists_high;
char unused_text[62];
int allow_ports;
int allow_planets;
int allow_photon;
int allow_navhaz;
int ports_low;
int ports_high;
int planets_low;
int planets_high;
int photon_low;
int photon_high;
int navhaz_low;
int navhaz_high;
char unused_settings[15];
int allow_stardock;
int allow_class0;
int allow_deployments;
int deployment_count;
int unused_cloak;
int allow_cloak;
int cloak_high;
int cloak_low;
int ferrenghi_low;
int ferrenghi_high;
int aliens_low;
int aliens_high;
int allow_alien_mood;
int allow_ferrenghi_mood;
char sysop_key[49];
struct game_config config;
int i;                                 /* i, j and k: shared by all functions  */
int j;
int k;
int unused_numbers[3];
int wrong_code;                        /* not 0: not activated                 */
int selected;
int *number_value;                     /* the selected setting, by its type    */
char *text_value;
char *switch_value;
int is_leaving;
char unused_records[643];
FILE *out_file;
struct sector sector;
int unused_list[7];
FILE *sector_file;
int noted_sectors[NOTES];              /* what note_sector() has seen          */
int noted_mines[NOTES];
long noted_fighters[NOTES];
int noted_navhaz[NOTES];
char number_text[20];
BTVFILE *game_file;
int module_number;
FILE *messages;
FILE *settings_file;                   /* Original: closed, but never opened   */
int time_is;
int today_is;
char *time_text;
char *date_text;
int panel_is_closed=1;                 /* nobody works on the control panel    */
int deployments_left=0;
int old_stardock=-1;
int new_stardock=-1;
int note=0;                            /* next free place in the notes         */
int unused_last_sector=-1;             /* set, but never read                  */

struct field fields[FIELDS]={
     { 5,22,&allow_ferrenghal,SWITCH_FIELD,0,0},
     { 6,22,&allow_hunters,SWITCH_FIELD,0,0},
     { 6,43,&allow_wanderer,SWITCH_FIELD,0,0},
     { 6,69,&allow_bonesmasher,SWITCH_FIELD,0,0},
     { 7,22,&allow_wormhole,SWITCH_FIELD,0,0},
     { 7,43,&allow_stardock,SWITCH_FIELD,0,0},
     { 7,69,&allow_class0,SWITCH_FIELD,0,0},
     { 8,22,&allow_colonists,SWITCH_FIELD,0,0},
     { 8,39,&colonists_low,NUMBER_FIELD,24,31000},
     { 8,60,&colonists_high,NUMBER_FIELD,36,32000},
     { 9,22,&allow_turns,SWITCH_FIELD,0,0},
     { 9,39,&turns_low,NUMBER_FIELD,200,4500},
     { 9,60,&turns_high,NUMBER_FIELD,500,5000},
     {10,22,&allow_ports,SWITCH_FIELD,0,0},
     {10,39,&ports_low,NUMBER_FIELD,2,14},
     {10,60,&ports_high,NUMBER_FIELD,3,21},
     {11,22,&allow_photon,SWITCH_FIELD,0,0},
     {11,39,&photon_low,NUMBER_FIELD,0,50},
     {11,60,&photon_high,NUMBER_FIELD,3,60},
     {12,22,&allow_navhaz,SWITCH_FIELD,0,0},
     {12,39,&navhaz_low,NUMBER_FIELD,2,80},
     {12,60,&navhaz_high,NUMBER_FIELD,5,90},
     {13,22,&allow_planets,SWITCH_FIELD,0,0},
     {13,39,&planets_low,NUMBER_FIELD,2,20},
     {13,60,&planets_high,NUMBER_FIELD,5,50},
     {14,22,&allow_cloak,SWITCH_FIELD,0,0},
     {14,39,&cloak_low,NUMBER_FIELD,1,80},
     {14,60,&cloak_high,NUMBER_FIELD,3,90},
     {15,22,&allow_rewarps,SWITCH_FIELD,0,0},
     {15,60,&rewarp_count,NUMBER_FIELD,1,90},
     {16,22,&allow_ferrenghi_mood,SWITCH_FIELD,0,0},
     {16,39,&ferrenghi_low,NUMBER_FIELD,5,14},
     {16,60,&ferrenghi_high,NUMBER_FIELD,6,15},
     {17,22,&allow_alien_mood,SWITCH_FIELD,0,0},
     {17,39,&aliens_low,NUMBER_FIELD,5,14},
     {17,60,&aliens_high,NUMBER_FIELD,6,15},
     {18,22,&allow_deployments,SWITCH_FIELD,0,0},
     {18,60,&deployment_count,NUMBER_FIELD,1,99}
};
int next_setting=400;                  /* see save_next_setting()              */

struct module twarped_module={
     "",                               /* the name comes from NTHTWARP.MDF     */
     NULL,
     panel_input,
     panel_status,
     NULL,
     NULL,
     NULL,
     nightly_cleanup,
     NULL,
     close_messages
};

void EXPORT
init__nthtwarp(void)
{
     start_log();
     write_log("Register NTHTWARP.MDF");
     stzcpy(twarped_module.descrp,gmdnam("NTHTWARP.MDF"),MNMSIZ);
     module_number=register_module(&twarped_module);
     write_log("OPEN NTHTWARP.MDF");
     messages=opnmsg("NTHTWARP.MCV");
     dclvda(82);
     write_log("Initialize Defaults");
     set_defaults();
     shocst("T-Warped! ver 2.01h","%s","");
     write_log("Load MSG settings");
     load_options();
     strcpy(bbs_path,"");
     strcpy(game_path,"HVSTWDAT\\");
     strcpy(sysop_key,"SYSOP");
     write_log("Load MSG settings from HVSTW.MSG");
     text_value=msgscan("HVSTW.MSG","TWPATH");
     write_log("Getting Reg Code");
     strcpy(game_path,text_value);
     text_value=msgscan("NTHTWARP.MSG","NTHWARPC");
     strcpy(activation,text_value);
     write_log("Getting SYS Key from HVSTW.MSG");
     text_value=msgscan("HVSTW.MSG","TWSYSOP");
     strcpy(sysop_key,text_value);
     strcpy(serial,bturno);
     write_log("Checking Reg Code");
     check_activation();
     write_log("Appending Users Log (stuff they see)");
     append_user_log();
}

#include "license.h"

void
unused_logon(void)
{
}

void
unused_logoff(void)
{
}

void
unused_hangup(void)
{
}

int
panel_input(void)                      /* the user has pressed Enter           */
{
     int value,is_good;

     setmbk(messages);
     if (wrong_code == 0) {
          prf("STATUS : Registered.");
     }
     else {
          prf("STATUS : Preview.");
     }
     if (!gen_haskey(sysop_key,usrnum,usrptr)) {
          prf(">> Sorry, but you need the %s key to access this module.\n",sysop_key);
          outprf(usrnum);
          return(0);
     }
     is_leaving=0;
     next_setting=400;
     do {
          bgncnc();
          switch (usrptr->substt) {
          case ST_START:
               write_log("Changing Settings (online)");
               panel_is_closed=0;
               cncchr();
               outprf(usrnum);
               usrptr->substt=ST_MOVING;
               prf(CLEAR_SCREEN);
               prfmsg(HOWDY);
               prfmsg(SCREEN);
               for (i = 0 ; i < FIELDS ; i++) {
                    selected=i;
                    select_field(i);
                    set_color(PLAIN);
                    show_field(i);
               }
               selected=1;
               select_field(1);
               set_color(SELECTED);
               btuech(usrnum,0);
               btuinj(usrnum,CYCLE);
               break;
          case ST_MOVING:
               if (*margv[0] == ' ') {
                    usrptr->substt=ST_TYPING;
               }
               if (is_leaving != 0) {
                    if (check_settings()) {
                         echon();
                         return(0);
                    }
               }
               btuinj(usrnum,CYCLE);
               break;
          case ST_TYPING:
               echon();
               if (*margv[0] == 'x' || *margv[0] == 'X') {
                    if (check_settings()) {
                         panel_is_closed=1;
                         return(0);
                    }
               }
               switch (fields[selected].type) {
               case NUMBER_FIELD:
                    value=cncint();
                    is_good=1;
                    if (fields[selected].lowest > value) {
                         is_good=0;
                         move_cursor(22,1);
                         prf(CLEAR_LINE);
                         move_cursor(22,1);
                         prf("Value should be at least %d.",fields[selected].lowest);
                         outprf(usrnum);
                    }
                    if (fields[selected].highest < value) {
                         is_good=0;
                         move_cursor(22,1);
                         prf(CLEAR_LINE);
                         move_cursor(22,1);
                         prf("Value should be %d or less.",fields[selected].highest);
                         outprf(usrnum);
                    }
                    if (is_good) {
                         *number_value=value;
                         move_cursor(22,1);
                         prf(CLEAR_LINE);
                         outprf(usrnum);
                    }
                    break;
               case TEXT_FIELD:
                    strcpy(text_value,margv[0]);
                    move_cursor(22,1);
                    prf(CLEAR_LINE);
                    outprf(usrnum);
                    break;
               }
               btuech(usrnum,0);
               usrptr->substt=ST_MOVING;
               set_color(SELECTED);
               break;
          case ST_LEAVING:
               if (check_settings()) {
                    echon();
                    panel_is_closed=1;
                    return(0);
               }
               break;
          }
     } while (!endcnc());
     outprf(usrnum);
     rstmbk();
     return(1);
}

void
panel_status(void)                     /* single keys on the control panel     */
{
     char key;

     if (panel_is_closed) {
          dfsthn();
     }
     if (status == CYCLE) {
          switch (usrptr->substt) {
          case ST_MOVING:
               for (i = 0 ; i < 10 ; i++) {
                    *(vdaptr+i+2)=0;
               }
               i=btuica(usrnum,vdaptr+2,9);
               key=vdaptr[2];
               if (key == 'r' || key == 'R') {
                    redraw_panel();
               }
               if (key == 'x' || key == 'X') {
                    echon();
                    is_leaving=1;
                    usrptr->substt=ST_LEAVING;
                    move_cursor(22,1);
                    prf("--<Press ENTER>--");
                    outprf(usrnum);
                    return;
               }
               if (key == ' ' && usrptr->substt == ST_MOVING) {
                    if (fields[selected].type != SWITCH_FIELD) {
                         usrptr->substt=ST_TYPING;
                         move_cursor(22,1);
                         echon();
                         prf("New Value");
                         switch (fields[selected].type) {
                         case NUMBER_FIELD:
                              prf(" between %d and %d",fields[selected].lowest,fields[selected].highest);
                              break;
                         case TEXT_FIELD:
                              prf(" (Maximum length %d characters)",fields[selected].highest);
                              break;
                         }
                         prf(" : ");
                         outprf(usrnum);
                    }
                    else {
                         if (*switch_value == 0) {
                              *switch_value=1;
                         }
                         else {
                              *switch_value=0;
                         }
                         set_color(SELECTED);
                    }
               }
               else if (i > 0) {
                    move_selection();
               }
               break;
          }
          dfsthn();
          btuinj(usrnum,CYCLE);
     }
}

void
move_selection(void)                   /* the last letter of an arrow key      */
{
     char key;

     key=vdaptr[3];
     set_color(PLAIN);
     if (key == 'D') {
          selected--;
          if (selected < 0) {
               selected=FIELDS-1;
          }
     }
     if (key == 'C') {
          selected++;
          if (selected > FIELDS-1) {
               selected=0;
          }
     }
     select_field(selected);
     set_color(SELECTED);
}

void
set_color(int style)                   /* and show the selected setting in it  */
{
     int foreground,background,intensity;

     switch (style) {
     case SELECTED:
          foreground=37;
          background=40;
          intensity=1;
          break;
     case PLAIN:
          foreground=30;
          background=47;
          intensity=0;
          break;
     case HEADING:
          foreground=37;
          background=44;
          intensity=1;
          break;
     }
     sprintf(line,"\x1B[%d;%d;%dm",intensity,foreground,background);
     prf(line);
     outprf(usrnum);
     show_field(selected);
     move_cursor(21,60);
}

void
show_field(int number)
{
     int column,row;
     char position[32];

     switch (fields[number].type) {
     case NUMBER_FIELD:
          sprintf(line,"%d",*number_value);
          if (strlen(line) < 5) {
               while (strlen(line) < 5) {
                    strcat(line," ");
               }
          }
          break;
     case TEXT_FIELD:
          strcpy(line,text_value);
          break;
     case SWITCH_FIELD:
          if (*switch_value == 0) {
               strcpy(line,"OFF");
          }
          else {
               strcpy(line," ON");
          }
          break;
     }
     column=fields[number].column;
     row=fields[number].row;
     sprintf(position,"\x1B[%d;%dH",row,column);
     prf("\x1B[%d;%dH%s",row,column,line);
     outprf(usrnum);
}

void
select_field(int number)
{
     number_value=fields[number].value;
     text_value=fields[number].value;
     switch_value=fields[number].value;
}

int
unused_global(int number)
{
     usrptr->state=module_number;
     setmbk(messages);
     if (number == 0) {
     }
     return(0);
}

void
close_messages(void)                   /* the BBS shuts down                   */
{
     clsmsg(messages);
}

void
move_ferrenghi(void)                   /* send the Ferrenghi hunting           */
{
     struct ferrenghi hunter;
     struct game_config game;
     int target,is_more;

     is_more=1;
     memset(&hunter,0,sizeof(struct ferrenghi));
     memset(&game,0,sizeof(struct game_config));
     if ((text_file=fopen("HVSTW.CFG","rb")) == NULL) {
          return;
     }
     fread(&game,sizeof(struct game_config),1,text_file);
     fclose(text_file);
     target=random(game.sectors-3)+1;
     if (random(10) == 5) {
          target=game.stardock;
     }
     else if (random(10) == 5) {
          target=1;
     }
     game_file=opnbtv("HVSTWFER.DAT",sizeof(struct ferrenghi));
     setbtv(game_file);
     if (slobtv(&hunter) > 0) {
          hunter.sector=target;
          hunter.mood=random(3);
          hunter.ship[0]=random(game.ships/2)+1;
          hunter.ship[1]=random(game.ships/2)+1;
          hunter.ship[2]=random(game.ships/2)+1;
          upvbtv(&hunter,sizeof(struct ferrenghi));
          while (is_more == 1) {
               is_more=snxbtv(&hunter);
               if (is_more == 1) {
                    hunter.sector=target;
                    hunter.ship[0]=random(game.ships/2)+1;
                    hunter.ship[1]=random(game.ships/2)+1;
                    hunter.ship[2]=random(game.ships/2)+1;
                    upvbtv(&hunter,sizeof(struct ferrenghi));
                    hunter.mood=random(3);       /* Original: after the update */
               }
               if (random(20) == 14) {           /* the next group             */
                    target=random(game.sectors-3)+1;
                    if (random(10) == 5) {
                         target=game.stardock;
                    }
                    else if (random(10) == 5) {
                         target=1;
                    }
               }
          }
     }
     clsbtv(game_file);
     rstbtv();
}

void
move_cursor(int row,int column)
{
     prf("\x1B[%d;%dH",row,column);
     outprf(usrnum);
}

void
set_defaults(void)
{
     strcpy(activation,"REGCODE");
     strcpy(bbs_path,"\\BBSV6\\");
     strcpy(game_path,"\\BBSV6\\HVSTWDAT\\");
     allow_wormhole=0;
     allow_stardock=0;
     allow_class0=0;
     allow_colonists=0;
     colonists_low=1200;
     colonists_high=30000;
     allow_turns=0;
     turns_low=1000;
     turns_high=1500;
     allow_ports=0;
     ports_low=4;
     ports_high=7;
     allow_photon=0;
     photon_low=1;
     photon_high=35;
     allow_navhaz=0;
     navhaz_low=3;
     navhaz_high=90;
     allow_planets=0;
     planets_low=5;
     planets_high=10;
     allow_cloak=0;
     cloak_low=3;
     cloak_high=70;
     allow_rewarps=0;
     rewarp_count=10;
     allow_ferrenghi_mood=0;
     ferrenghi_low=5;
     ferrenghi_high=10;
     allow_alien_mood=0;
     aliens_low=5;
     aliens_high=10;
     allow_deployments=0;
     deployment_count=5;
     allow_ferrenghal=1;
     allow_hunters=1;
     allow_wanderer=1;
     allow_bonesmasher=0;
}

int
check_settings(void)                   /* save them if they make sense         */
{
     int is_good;

     is_good=1;
     write_log("Checking Settings (online)");
     prf("\x1B[2JChecking Your Settings\n\n");
     outprf(usrnum);
     if (allow_colonists != 0 && colonists_low > colonists_high) {
          is_good=0;
          prf("Colonist Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_turns != 0 && turns_low > turns_high) {
          is_good=0;
          prf("Turns Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_ports != 0 && ports_low > ports_high) {
          is_good=0;
          prf("Port Regeneration Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_photon != 0 && photon_low > photon_high) {
          is_good=0;
          prf("Photon Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_navhaz != 0 && navhaz_low > navhaz_high) {
          is_good=0;
          prf("Nav Haz Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_planets != 0 && planets_low > planets_high) {
          is_good=0;
          prf("Planet Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_cloak != 0 && cloak_low > cloak_high) {
          is_good=0;
          prf("Cloak Failure Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_ferrenghi_mood != 0 && ferrenghi_low > ferrenghi_high) {
          is_good=0;
          prf("Ferrenghi Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (allow_alien_mood != 0 && aliens_low > aliens_high) {
          is_good=0;
          prf("Alien Skittish Minimum Setting is higher than the Max, can't do that.\n");
     }
     if (is_good) {
          prf("Your settings will work just fine.\n");
          start_saving();
          return(1);
     }
     prf("Please fix these items, then the configuration will be saved.\n");
     outprf(usrnum);
     return(1);                        /* Original: also when they are wrong   */
}

void
start_saving(void)
{
     next_setting=0;
     rtkick(10,save_next_setting);
}

void
load_settings_file(void)               /* an older format; never called        */
{
     FILE *file;

     wormhole=-1;
     file=fopen("NTHTWARP.DAT","rb");
     if (file != NULL) {
          fread(&wormhole,sizeof(int),1,file);
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               fread(&wormhole_warp[i],sizeof(int),1,file);
          }
     }
     fclose(file);
     if ((text_file=fopen("NTHTWARP.CFG","rt")) == NULL) {
          prf("No settings file found. Using defaults.\n");
          outprf(usrnum);
          return;
     }
     read_line(NULL);
     if (line[0] == 'N' && line[1] == 'T' && line[4] == 'W') {
          read_line(activation);
          strcpy(activation,line);
          read_line(game_path);
          strcpy(game_path,line);
          read_number(&allow_wormhole);
          read_number(&allow_stardock);
          read_number(&allow_class0);
          read_number(&allow_colonists);
          read_number(&colonists_low);
          read_number(&colonists_high);
          read_number(&allow_turns);
          read_number(&turns_low);
          read_number(&turns_high);
          read_number(&allow_ports);
          read_number(&ports_low);
          read_number(&ports_high);
          read_number(&allow_photon);
          read_number(&photon_low);
          read_number(&photon_high);
          read_number(&allow_navhaz);
          read_number(&navhaz_low);
          read_number(&navhaz_high);
          read_number(&allow_planets);
          read_number(&planets_low);
          read_number(&planets_high);
          read_number(&allow_cloak);
          read_number(&cloak_low);
          read_number(&cloak_high);
          read_number(&allow_rewarps);
          read_number(&rewarp_count);
          read_number(&allow_ferrenghi_mood);
          read_number(&ferrenghi_low);
          read_number(&ferrenghi_high);
          read_number(&allow_alien_mood);
          read_number(&aliens_low);
          read_number(&aliens_high);
          read_number(&allow_deployments);
          read_number(&deployment_count);
          fclose(settings_file);
     }
}

void
read_line(char *text)                  /* Original: its parameter is not used  */
{
     NEXT_LINE();
}

void
read_number(int *number)
{
     NEXT_LINE();
     if (number != NULL) {
          *number=atoi(line);
     }
}

void
redraw_panel(void)
{
     int was_selected;

     was_selected=selected;
     setmbk(messages);
     prf(CLEAR_SCREEN);
     outprf(usrnum);
     prfmsg(SCREEN);
     for (i = 0 ; i < 34 ; i++) {      /* Original: not the last four settings */
          selected=i;
          select_field(i);
          set_color(PLAIN);
          show_field(i);
     }
     selected=was_selected;
     set_color(SELECTED);
}

void
trace(char *text)                      /* switched off in the release          */
{
}

void
nightly_cleanup(void)
{
     FILE *file;
     FILE *config_file;

     write_log("Starting Cleanup (internal Portion)");
     unused_last_sector=-1;
     for (i = 0 ; i < 7 ; i++) {
          unused_list[i]=-1;
     }
     if (wrong_code != 0) {
          shocst("T-Warped Wrong Reg Code.","%s","");
          write_log("Check your Reg Code! It's not matching!");
          return;
     }
     shocst("T-Warped! v2.01h Working...","%s","");
     write_log("Reading HVSTW.CFG");
     file=fopen("HVSTW.CFG","rb");
     unused_deployed=0;
     deployed=0;
     if (file == NULL) {
          return;
     }
     fread(&config,sizeof(struct game_config),1,file);
     if (config.game_id != game_id) {  /* a new game: forget the wormhole      */
          wormhole=0;
     }
     game_id=config.game_id;
     fclose(file);
     if (config.sectors < 1) {
          return;
     }
     write_log("Allocating Some Memory");
     trace("alcmem");
     warps=alcmem(sizeof(int)*SECTOR_WARPS*SECTORS_MAX);
     map=alcmem(sizeof(struct sector_map));
     sector_file=fopen("HVSTWSEC.D8A","rb");
     file=fopen("HVSTWDAT\\HVSTWSEC.D8A","wb");
     trace("read sectors");
     write_log("Reading Links From HVSTWSEC.D8A");
     for (i = 1 ; i < config.sectors+1 ; i++) {
          fread(&sector,sizeof(struct sector),1,sector_file);
          fwrite(&sector,sizeof(struct sector),1,file);
          for (j = 0 ; j < SECTOR_WARPS ; j++) {
               warps[i][j]=sector.warp[j];
          }
          map->port[i]=sector.port;
          map->fighters[i]=0;
          if (sector.fighters > 0) {
               map->fighters[i]=0;     /* Original: fighters never count       */
          }
          map->navhaz[i]=sector.navhaz;
          map->mines[i]=sector.mines;
     }
     fclose(sector_file);
     fclose(file);
     trace("sectors in");
     if (allow_wormhole != 0) {
          write_log("Doing Wormhole");
          move_wormhole();
     }
     if (allow_stardock != 0) {
          write_log("Doing Floating StarDock");
          move_stardock();
     }
     if (allow_class0 != 0) {
          write_log("Doing Floating Class -0-'s");
          move_class0_ports();
     }
     if (allow_rewarps != 0) {
          write_log("Doing Rewarps");
          rewarp_sectors();
     }
     if (allow_hunters != 0) {
          write_log("Doing Smart Ferrballs");
          move_ferrenghi();
     }
     write_log("Doing Wanderer");
     move_planets();
     deployments_left=deployment_count;
     deployed=0;
     write_log("Doing Config Level Changes");
     change_config();
     write_log("Exporting NTHSEC.D8A");
     trace("write sectors");
     sector_file=fopen("HVSTWDAT\\HVSTWSEC.D8A","rb");
     file=fopen("NTHSEC.D8A","wb");
     note=0;
     for (i = 1 ; i < config.sectors+1 ; i++) {
          fread(&sector,sizeof(struct sector),1,sector_file);
          if (i == old_stardock) {
               strcpy(sector.beacon,"");
          }
          if (i == new_stardock) {
               strcpy(sector.beacon,"FedSpace Fedlaw Enforced.");
          }
          if (i == config.stardock) {
               sector.port=STARDOCK_PORT;
          }
          if (allow_ferrenghal > 0 && i == config.ferrenghal && sector.fighters == 0) {
               sector.fighters=50000L;
               sector.fighter_owner=FERRENGHI;
          }
          for (j = 0 ; j < SECTOR_WARPS ; j++) {
               sector.warp[j]=warps[i][j];
          }
          sector.port=map->port[i];
          if (random(5) == 3) {
               note_sector();
          }
          if (sector.fighter_owner == ALIENS) {
               sector.fighters=0;
               sector.limpets=0;
               sector.fighter_owner=0;
               sector.mine_owner=0;
          }
          if (allow_deployments != 0 && random(1000) == 4 && i > 11) {
               write_log("Doing Angry Aliens");
               deploy_aliens();
          }
          fwrite(&sector,sizeof(struct sector),1,file);
          if (sector.number != i) {
               sprintf(line,"Sector Num Mismatch:%d:%d:",sector.number,i);
               trace(line);
          }
     }
     fclose(sector_file);
     fclose(file);
     trace("free mem");
     free(warps);
     free(map);
     trace("write cfg");
     write_log("Writing HVSTW.CFG");
     config_file=fopen("HVSTW.CFG","wb");
     fwrite(&config,sizeof(struct game_config),1,config_file);
     fclose(config_file);
     note=0;
     trace("dump stuff");
     write_log("Freeing Memory");
     write_user_log();
     end_cleanup();
     trace("finished");
     write_log("All finished, onto the next module...");
}

void
change_config(void)                    /* vary the limits of the game          */
{
     int range;

     trace("config");
     if (allow_cloak != 0) {
          range=cloak_high-cloak_low;
          config.cloak_failure=cloak_low+random(range);
     }
     if (allow_colonists != 0) {
          range=colonists_high-colonists_low;
          config.colonists=colonists_low+random(range);
     }
     if (allow_turns != 0) {
          range=turns_high-turns_low;
          config.turns=turns_low+random(range);
     }
     if (allow_ports != 0) {
          range=ports_high-ports_low;
          config.port_regen=ports_low+random(range);
     }
     if (allow_photon != 0) {
          range=photon_high-photon_low;
          config.photon_time=photon_low+random(range);
     }
     if (allow_navhaz != 0) {
          range=navhaz_high-navhaz_low;
          config.navhaz_decay=navhaz_low+random(range);
     }
     if (allow_planets != 0) {
          range=planets_high-planets_low;
          config.planet_max=planets_low+random(range);
     }
     if (allow_ferrenghi_mood != 0) {
          range=ferrenghi_high-ferrenghi_low;
          config.ferrenghi_skittish=ferrenghi_low+random(range);
     }
     if (allow_alien_mood != 0) {
          range=aliens_high-aliens_low;
          config.alien_skittish=aliens_low+random(range);
     }
}

void
move_wormhole(void)
{
     int was_there;

     was_there=1;
     i=0;
     trace("wormhole");
     while (i < SECTOR_WARPS && wormhole_warp[i] == 0) {
          i++;
     }
     if (i > SECTOR_WARPS-1) {
          was_there=0;
     }
     if (wormhole > 0 && wormhole < config.sectors && was_there) {
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               warps[wormhole][i]=wormhole_warp[i];
          }
     }
     wormhole=random_sector();
     for (i = 0 ; i < SECTOR_WARPS ; i++) {
          wormhole_warp[i]=warps[wormhole][i];
          warps[wormhole][i]=random_sector();
     }
     save_number(wormhole,"WORMSEC");
     save_number(wormhole_warp[0],"WORMS1");
     save_number(wormhole_warp[1],"WORMS2");
     save_number(wormhole_warp[2],"WORMS3");
     save_number(wormhole_warp[3],"WORMS4");
     save_number(wormhole_warp[4],"WORMS5");
     save_number(wormhole_warp[5],"WORMS6");
     save_number(game_id,"CHKSUM");
     applyem("NTHTWARP.MSG");
}

void
move_class0_ports(void)
{
     int unset_port,old,new,number;

     for (number = 0 ; number < CLASS0_PORTS ; number++) {
          new=find_free_sector();
          old=config.class0[number];
          if ((old < 1 || old > config.sectors) && new == 0) {
               while (new == 0) {      /* the port must be somewhere           */
                    new=find_free_sector();
               }
          }
          if (new > 0) {
               trace("class -0- float");
               if (old > 0 || old < config.sectors+1) {
                    map->port[old]=0;
               }
               map->port[new]=unset_port;        /* Original: never set        */
               config.class0[number]=new;
               memset(&port,0,sizeof(struct port));
               if (number == 0) {
                    port.number=2;
                    map->port[new]=2;
               }
               else {
                    port.number=3;
                    map->port[new]=3;
               }
               port.sector=new;
               game_file=opnbtv("HVSTWPOR.DAT",sizeof(struct port));
               setbtv(game_file);
               if (acqbtv(&port,&port,0)) {
                    port.sector=new;
                    upvbtv(&port,sizeof(struct port));
               }
               clsbtv(game_file);
          }
     }
}

void
move_stardock(void)
{
     int old,new;

     old=config.stardock;
     new=find_free_sector();
     if ((old < 1 || old > config.sectors) && new == 0) {
          while (new == 0) {
               new=find_free_sector();
          }
     }
     if (new != 0) {
          old_stardock=old;
          new_stardock=new;
          trace("sd float");
          map->port[old]=0;
          config.stardock=new;
          map->port[new]=STARDOCK_PORT;
          memset(&port,0,sizeof(struct port));
          port.number=STARDOCK_PORT;
          port.sector=new;
          game_file=opnbtv("HVSTWPOR.DAT",sizeof(struct port));
          setbtv(game_file);
          if (acqbtv(&port,&port,0)) {
               port.sector=new;
               upvbtv(&port,sizeof(struct port));
          }
          clsbtv(game_file);
     }
}

int
find_free_sector(void)                 /* six warps and nothing else there     */
{
     i=0;
     k=400;
     while (i == 0 && k > 0) {
          j=random_sector();
          if (warps[j][5] != 0 && map->port[j] == 0 && map->fighters[j] == 0 && map->mines[j] == 0) {
               return(j);
          }
          k--;
     }
     return(0);
}

void
unused_note(int number)
{
}

void
change_warp(int sector,int to,int from)          /* never called               */
{
     int n;

     n=0;
     if (warps[sector][n] != from) {
          while (n < SECTOR_WARPS && warps[sector][n] != from) {
               n++;
          }
     }
     if (warps[sector][n] == from && n < SECTOR_WARPS) {
          warps[sector][n]=to;
          if (to != 8000) {
               fprintf(out_file,"--> Sector %d, warp %d changed to %d\n",sector,n,to);
          }
     }
}

void
rewarp_sectors(void)                   /* Original: writes a report on swaps,  */
{                                      /*   but this version swaps nothing     */
     int count,n;
     register int first;
     int second;
     char title[40];

     rewarped=0;
     trace("rewarps");
     out_file=fopen("WARPS.TXT","wt");
     for (count = 0 ; count < rewarp_count ; count++) {
          sprintf(title,"Rewarping %d",count);
          first=random_sector();
          second=random_sector();
          if (first == second) {
               while (first == second) {
                    second=random_sector();
               }
          }
          fprintf(out_file,"-----[ Flipping sectors %d and %d.]------\n",first,second);
          fprintf(out_file,"Original Warps For:%d - ",first);
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               if (warps[first][i] != 0) {
                    fprintf(out_file,"(%d) ",warps[first][i]);
               }
          }
          fprintf(out_file,"\n");
          fprintf(out_file,"Original Warps For:%d - ",second);
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               if (warps[second][i] != 0) {
                    fprintf(out_file,"(%d) ",warps[second][i]);
               }
          }
          fprintf(out_file,"\n");
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
          }
          fprintf(out_file,"New Warps For     :%d - ",first);
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               if (warps[first][i] != 0) {
                    fprintf(out_file,"(%d) ",warps[first][i]);
               }
          }
          fprintf(out_file,"\n");
          fprintf(out_file,"New Warps For     :%d - ",second);
          for (i = 0 ; i < SECTOR_WARPS ; i++) {
               if (warps[second][i] != 0) {
                    fprintf(out_file,"(%d) ",warps[second][i]);
               }
          }
          fprintf(out_file,"\n");
          for (n = 1 ; n < config.sectors+1 ; n++) {
          }
     }
     fclose(out_file);
     unlink("warps.txt");              /* Original: the report itself          */
}

void
deploy_aliens(void)                    /* in the sector being written          */
{
     if (deployments_left > 0) {
          trace("aliens");
          deployments_left--;
          deployed++;
          if (sector.fighters == 0 && sector.fighter_owner == 0 && sector.mines == 0 && sector.limpets == 0) {
               sector.fighters=random(config.ships)*10+3L;
               sector.limpets=random(15);
               sector.fighter_owner=ALIENS;
               sector.mine_owner=ALIENS;
               deployed++;             /* Original: counted twice              */
          }
     }
     fclose(out_file);                 /* Original: closed long ago            */
}

void
move_planets(void)                     /* wanderer, BoneSmasher and Ferrenghal */
{
     struct planet planet;

     if (allow_wanderer+allow_bonesmasher+allow_ferrenghal < 1) {
          return;
     }
     trace("start planets");
     memset(&planet,0,sizeof(struct planet));
     planet.number=config.planets-1;
     game_file=opnbtv("HVSTWPLN.DAT",sizeof(struct planet));
     setbtv(game_file);
     if (allow_wanderer != 0) {
          if (acqbtv(&planet,&planet,0)) {
               trace("wanderer");
               i=strcmp(planet.owner,"▄Order▄");
               if (i == 0 || planet.sector < 2) {
                    planet.sector=random(config.sectors-20)+10;
                    strcpy(planet.owner,"▄Order▄");
                    strcpy(planet.name,"▄ Wanderer ▄");
                    planet.fuel_colonists=random(1000);
                    planet.organics_colonists=random(1000);
                    planet.equipment_colonists=random(1000);
                    planet.fuel=random(100);
                    planet.organics=random(600);
                    planet.equipment=random(500);
                    planet.fighters=random(1000);
                    planet.transporter=0;
                    planet.citadel=0;
                    planet.planet_class=1;
                    planet.fighter_owner=ALIENS;
               }
               upvbtv(&planet,sizeof(struct planet));
          }
     }
     memset(&planet,0,sizeof(struct planet));
     planet.number=config.planets-2;
     if (allow_bonesmasher != 0) {
          if (acqbtv(&planet,&planet,0)) {
               trace("boner");
               i=strcmp(planet.owner,"▄Chaos▄");
               if (i == 0 || planet.sector < 2) {
                    planet.sector=random(config.sectors-20)+10;
                    strcpy(planet.owner,"▄Chaos▄");
                    strcpy(planet.name,"▄ BoneSmasher ▄");
                    planet.fuel_colonists=random(4000);
                    planet.organics_colonists=random(4000);
                    planet.equipment_colonists=random(4000);
                    planet.fuel=1000000L;
                    planet.organics=random(6000);
                    planet.equipment=random(5000);
                    planet.fighters=1000000L;
                    planet.transporter=random(30);
                    planet.citadel=5;
                    planet.planet_class=6;
                    planet.atmosphere_cannon=10;
                    planet.sector_cannon=0;
                    planet.shields=60000;
                    planet.interdictor=0;
                    planet.fighter_owner=ALIENS;
               }
               upvbtv(&planet,sizeof(struct planet));
          }
     }
     memset(&planet,0,sizeof(struct planet));
     planet.number=FERRENGHAL_PLANET;
     if (allow_ferrenghal != 0) {
          if (acqbtv(&planet,&planet,0)) {
               if (planet.fighter_owner == FERRENGHI) {
                    trace("ferrengal");
                    strcpy(planet.owner,"▄Void▄");
                    strcpy(planet.name,"▄▌Ferrenghal▐▄");
                    planet.fuel_colonists=random(4000);
                    planet.organics_colonists=random(4000);
                    planet.equipment_colonists=random(4000);
                    planet.fuel=1000000L;
                    planet.organics=random(6000);
                    planet.equipment=random(5000);
                    planet.fighters=1000000L;
                    planet.transporter=random(30);
                    planet.citadel=5;
                    planet.planet_class=6;
                    planet.atmosphere_cannon=10;
                    planet.sector_cannon=1;
                    planet.shields=60000;
                    planet.interdictor=0;
                    upvbtv(&planet,sizeof(struct planet));
               }
          }
     }
     clsbtv(game_file);
     trace("planets done");
     rstbtv();
}

void
write_user_log(void)                   /* NTHTWARP.IBM, filled in              */
{
     trace("log stuff");
     out_file=fopen("HVSTWDAT\\ADDTO.LOG","wt");
     if (out_file != NULL) {
          text_file=fopen("NTHTWARP.IBM","rt");
          fprintf(out_file,"\n");
          for (j = 0 ; j < 3 ; j++) {
               NEXT_LINE();
               fprintf(out_file,"%s\n",line);
          }
          NEXT_LINE();
          if (allow_ferrenghal == 0) {
               write_no(39);
          }
          if (allow_bonesmasher == 0) {
               write_no(82);
          }
          if (allow_wanderer == 0) {
               write_no(122);
          }
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          if (allow_stardock == 0) {
               write_no(39);
          }
          if (allow_class0 == 0) {
               write_no(82);
          }
          if (allow_wormhole == 0) {
               write_no(122);
          }
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          draw_bar(allow_colonists,colonists_low,colonists_high,32,config.colonists);
          draw_bar(allow_turns,turns_low,turns_high,73,config.turns);
          draw_bar(allow_ports,ports_low,ports_high,115,config.port_regen);
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          draw_bar(allow_photon,photon_low,photon_high,32,config.photon_time);
          draw_bar(allow_cloak,cloak_low,cloak_high,73,config.cloak_failure);
          draw_bar(allow_planets,planets_low,planets_high,115,config.planet_max);
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          draw_bar(allow_navhaz,navhaz_low,navhaz_high,32,config.navhaz_decay);
          draw_bar(allow_rewarps,0,100,73,rewarped);
          draw_bar(allow_ferrenghi_mood,ferrenghi_low,ferrenghi_high,115,config.ferrenghi_skittish);
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          draw_bar(allow_alien_mood,aliens_low,aliens_high,32,config.alien_skittish);
          draw_bar(allow_deployments,0,100,73,deployed);
          if (allow_hunters == 0) {
               write_no(122);
          }
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          fprintf(out_file,"%s\n",line);
          NEXT_LINE();
          fprintf(out_file,"%s\n",line);
          note=0;
          for (k = 0 ; k < 4 ; k++) {
               NEXT_LINE();
               write_gossip();
               fprintf(out_file,"%s\n",line);
          }
          NEXT_LINE();
          fprintf(out_file,"%s\n",line);
          fprintf(out_file,"\n");
     }
     fclose(out_file);
     fclose(text_file);
}

void
draw_bar(int is_on,int lowest,int highest,int column,int value)
{
     int range;
     char text[12];

     strcpy(text,"│DISABLED│");
     if (is_on == 0) {
          for (i = 0 ; i < 10 ; i++) {
               line[column+i]=text[i];
          }
     }
     else {
          if ((range=highest-lowest) < 1) {
               i=0;
          }
          else {
               i=(value-lowest)*10/range;
          }
          j=10-i;
          if (j > 9) {
               j=9;
          }
          for (k = 0 ; k < j ; k++) {
               line[column+k]=' ';
          }
          line[column+k]='▐';
     }
}

void
write_no(int column)
{
     line[column]=' ';
     line[column+1]='N';
     line[column+2]='O';
}

void
unused_report(void)
{
}

void
end_cleanup(void)
{
}

void
load_options(void)
{
     setmbk(messages);
     allow_ferrenghal=ynopt(FERRSTK);
     allow_hunters=ynopt(FERRATK);
     allow_wanderer=ynopt(WANDER);
     allow_bonesmasher=ynopt(OUCH);
     allow_wormhole=ynopt(DOWORM);
     allow_stardock=ynopt(SDFLOAT);
     allow_class0=ynopt(CL0FLOAT);
     allow_colonists=ynopt(DOSLAVE);
     colonists_low=numopt(LOSLAVE,0,32000);
     colonists_high=numopt(HISLAVE,0,32000);
     allow_turns=ynopt(DOTURNS);
     turns_low=numopt(LOTURN,0,32000);
     turns_high=numopt(HITURN,0,32000);
     allow_ports=ynopt(DOPORTS);
     ports_low=numopt(LOPORT,0,32000);
     ports_high=numopt(HIPORT,0,32000);
     allow_photon=ynopt(DOPHOT);
     photon_low=numopt(LOPHOT,0,32000);
     photon_high=numopt(HIPHOT,0,32000);
     allow_navhaz=ynopt(DONAV);
     navhaz_low=numopt(LONAV,0,32000);
     navhaz_high=numopt(HINAV,0,32000);
     allow_planets=ynopt(DOPLANET);
     planets_low=numopt(LOPLAN,0,32000);
     planets_high=numopt(HIPLAN,0,32000);
     allow_cloak=ynopt(CLOAK);
     cloak_low=numopt(LOFAIL,0,32000);
     cloak_high=numopt(HIFAIL,0,32000);
     allow_rewarps=ynopt(REWARP);
     rewarp_count=numopt(NREWARP,0,32000);
     allow_ferrenghi_mood=ynopt(FERRSK);
     ferrenghi_low=numopt(LOFERR,0,32000);
     ferrenghi_high=numopt(HIFERR,0,32000);
     allow_alien_mood=ynopt(ALSK);
     aliens_low=numopt(LOALSK,0,32000);
     aliens_high=numopt(HIALSK,0,32000);
     allow_deployments=ynopt(ALRACE);
     deployment_count=numopt(ALAGR,0,32000);
     wormhole=numopt(WORMSEC,0,32000);
     wormhole_warp[0]=numopt(WORMS1,0,32000);
     wormhole_warp[1]=numopt(WORMS2,0,32000);
     wormhole_warp[2]=numopt(WORMS3,0,32000);
     wormhole_warp[3]=numopt(WORMS4,0,32000);
     wormhole_warp[4]=numopt(WORMS5,0,32000);
     wormhole_warp[5]=numopt(WORMS6,0,32000);
     game_id=numopt(CHKSUM,0,32000);
     rstmbk();
}

void
save_next_setting(void)                /* one at a time, to spare the BBS      */
{
     int is_more;

     is_more=1;
     setmbk(messages);
     switch (next_setting) {
     case 0:
          save_switch(allow_ferrenghal,"FERRSTK");
          break;
     case 1:
          save_switch(allow_hunters,"FERRATK");
          break;
     case 2:
          save_switch(allow_wanderer,"WANDER");
          break;
     case 3:
          save_switch(allow_bonesmasher,"OUCH");
          break;
     case 4:
          save_switch(allow_wormhole,"DOWORM");
          break;
     case 5:
          save_switch(allow_stardock,"SDFLOAT");
          break;
     case 6:
          save_switch(allow_class0,"CL0FLOAT");
          break;
     case 7:
          save_switch(allow_colonists,"DOSLAVE");
          break;
     case 8:
          save_number(colonists_low,"LOSLAVE");
          break;
     case 9:
          save_number(colonists_high,"HISLAVE");
          break;
     case 10:
          save_switch(allow_turns,"DOTURNS");
          break;
     case 11:
          save_number(turns_low,"LOTURN");
          break;
     case 12:
          save_number(turns_high,"HITURN");
          break;
     case 13:
          save_switch(allow_ports,"DOPORTS");
          break;
     case 14:
          save_number(ports_low,"LOPORT");
          break;
     case 15:
          save_number(ports_high,"HIPORT");
          break;
     case 16:
          save_switch(allow_photon,"DOPHOT");
          break;
     case 17:
          save_number(photon_low,"LOPHOT");
          break;
     case 18:
          save_number(photon_high,"HIPHOT");
          break;
     case 19:
          save_switch(allow_navhaz,"DONAV");
          break;
     case 20:
          save_number(navhaz_low,"LONAV");
          break;
     case 21:
          save_number(navhaz_high,"HINAV");
          break;
     case 22:
          save_switch(allow_planets,"DOPLANET");
          break;
     case 23:
          save_number(planets_low,"LOPLAN");
          break;
     case 24:
          save_number(planets_high,"HIPLAN");
          break;
     case 25:
          save_switch(allow_cloak,"CLOAK");
          break;
     case 26:
          save_number(cloak_low,"LOFAIL");
          break;
     case 27:
          save_number(cloak_high,"HIFAIL");
          break;
     case 28:
          save_switch(allow_rewarps,"REWARP");
          break;
     case 29:
          save_number(rewarp_count,"NREWARP");
          break;
     case 30:
          save_switch(allow_ferrenghi_mood,"FERRSK");
          break;
     case 31:
          save_number(ferrenghi_low,"LOFERR");
          break;
     case 32:
          save_number(ferrenghi_high,"HIFERR");
          break;
     case 33:
          save_switch(allow_alien_mood,"ALSK");
          break;
     case 34:
          save_number(aliens_low,"LOALSK");
          break;
     case 35:
          save_number(aliens_high,"HIALSK");
          break;
     case 36:
          save_switch(allow_deployments,"ALRACE");
          break;
     case 37:
          save_number(deployment_count,"ALAGR");
     default:
          is_more=0;
          shocst("T-Warped! Settings Saved","%s","");
     }
     applyem("NTHTWARP.MSG");
     next_setting++;
     if (is_more > 0) {
          rtkick(5,save_next_setting);
     }
}

void
save_switch(int is_on,char *name)
{
     if (is_on != 0) {
          setcnf(name,"YES");
     }
     else {
          setcnf(name,"NO");
     }
}

void
save_number(int value,char *name)
{
     char text[20];

     sprintf(text,"%d",value);
     setcnf(name,text);
}

void
remove_letter(int column)              /* never called                         */
{
     while (column < 290) {
          line[column]=line[column+1];
          column++;
     }
}

void
append_user_log(void)                  /* ADDTO.LOG to the end of HVSTWUSR.LOG */
{
     char line_end[10];

     line_end[0]='\n';
     line_end[1]=0;
     line_end[1]=0;
     line_end[2]=0;
     line_end[3]=0;
     line_end[4]=0;
     line_end[5]=0;
     text_file=fopen("HVSTWDAT\\ADDTO.LOG","rt");
     if (text_file != NULL) {
          out_file=fopen("HVSTWDAT\\HVSTWUSR.LOG","at");
          if (out_file == NULL) {
               out_file=fopen("HVSTWDAT\\HVSTWUSR.LOG","wt");
          }
          if (out_file == NULL) {
               fclose(text_file);
               return;
          }
          line[0]=1;
          while (line[0] != 0) {
               NEXT_LINE();
               for (i = 290 ; line[i] < 31 && i > 0 ; i--) {
                    line[i]=0;
               }
               if (i > 0) {
                    fprintf(out_file," %s%s",line,line_end);
               }
          }
          fclose(out_file);
     }
     fclose(text_file);
     unlink("HVSTWDAT\\ADDTO.LOG");
}

void
note_sector(void)                      /* for the gossip in the user log       */
{
     noted_sectors[note]=i;
     noted_mines[note]=sector.mines;
     noted_fighters[note]=sector.fighters;
     noted_navhaz[note]=sector.navhaz;
     note++;
     if (note > 9) {
          note=0;
     }
}

void
write_gossip(void)                     /* two rumours in one line              */
{
     char text[60];

     j=random(3);
     format_fighters(noted_fighters[note]);
     switch (j) {
     case 0:
          sprintf(text,"Sector %d has %s Fighters.",noted_sectors[note],number_text);
          break;
     case 1:
          sprintf(text,"Sector %d has %d Mines.",noted_sectors[note],noted_mines[note]);
          break;
     default:
          sprintf(text,"Sector %d has %d Debris.",noted_sectors[note],noted_navhaz[note]);
          break;
     }
     for (j = 0 ; text[j] != 0 ; j++) {
          if (text[j] != 0) {
               line[j+13]=text[j];
          }
     }
     note++;
     j=random(3);
     format_fighters(noted_fighters[note]);
     switch (j) {
     case 0:
          sprintf(text,"Sector %d has %s Fighters.",noted_sectors[note],number_text);
          break;
     case 1:
          sprintf(text,"Sector %d has %d Mines.",noted_sectors[note],noted_mines[note]);
          break;
     default:
          sprintf(text,"Sector %d has %d Debris.",noted_sectors[note],noted_navhaz[note]);
          break;
     }
     for (j = 0 ; text[j] != 0 ; j++) {
          if (text[j] != 0) {
               line[j+56]=text[j];
          }
     }
     note++;
}

void
unused_sector(int number)
{
}

void
unused_step(void)
{
}

void
unused_port(int number)
{
}

void
unused_planet(int number)
{
}

void
format_fighters(long number)           /* into number_text[]                   */
{
     int thousands,rest;
     char thousands_text[40];
     char rest_text[40];

     thousands=number/10000L;
     rest=number%10000L;
     strcpy(rest_text,"");
     strcpy(thousands_text,"");
     if (thousands > 0) {
          sprintf(thousands_text,"%d",thousands);
     }
     sprintf(rest_text,"%d",rest);
     if (strlen(rest_text) < 4 && thousands > 0) {
          while (strlen(rest_text) < 4) {
               strcpy(number_text,rest_text);
               sprintf(rest_text,"0%s",number_text);
          }
     }
     sprintf(number_text,"%s%s",thousands_text,rest_text);
}

void
restore_stardock(void)                 /* never called                         */
{
     text_file=fopen("HVSTW.CFG","rb");
     if (text_file == NULL) {
          return;
     }
     fread(&config,sizeof(struct game_config),1,text_file);
     fclose(text_file);
     memset(&port,0,sizeof(struct port));
     port.number=STARDOCK_PORT;
     game_file=opnbtv("HVSTWPOR.DAT",sizeof(struct port));
     setbtv(game_file);
     if (acqbtv(&port,&port,0)) {
          port.sector=config.stardock;
          upvbtv(&port,sizeof(struct port));
     }
     clsbtv(game_file);
}

void
start_log(void)
{
     time_is=now();
     today_is=today();
     date_text=ncdate(today_is);
     time_text=nctime(time_is);
     out_file=fopen("NTHTWARP.LOG","wt");
     sprintf(line,":STARTING TWARPED TODAY: DAY: %s TIME: %s",date_text,time_text);
     fprintf(out_file," %s\n",line);
     fclose(out_file);
}

void
write_log(char *text)
{
     time_is=now();
     today_is=today();
     date_text=ncdate(today_is);
     time_text=nctime(time_is);
     out_file=fopen("NTHTWARP.LOG","at");
     sprintf(line,":DAY: %s TIME: %s | %s",date_text,time_text,text);
     fprintf(out_file," %s\n",line);
     fclose(out_file);
}
