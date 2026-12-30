/* TWARPED.H: records and settings of T-Warped, the TradeWars 2002 add-on.
 *
 * TradeWars belongs to somebody else; only the fields T-Warped touches are known here.  "other" marks the rest. */

#define SECTORS_MAX    5003             /* sectors the work tables have room for */
#define SECTOR_WARPS   6
#define FIELDS         38               /* settings on the control panel         */
#define LINE_SIZE      320
#define LINE_READ      300
#define NOTES          12               /* sectors remembered for the user log   */

#define CLASS0_PORTS   2
#define STARDOCK_PORT  4                /* port numbers in HVSTWPOR.DAT          */
#define FERRENGHAL_PLANET 2

#define FERRENGHI      (-534)           /* owners that are not players           */
#define ALIENS         (-530)

#define TEXT_FIELD     1                /* types of a control panel setting      */
#define NUMBER_FIELD   2
#define SWITCH_FIELD   3

#define SELECTED       1                /* colours of a setting, see set_color() */
#define PLAIN          2
#define HEADING        3

#define ST_START       0                /* usrptr->substt                        */
#define ST_MOVING      2
#define ST_TYPING      3
#define ST_LEAVING     99

struct field {                          /* one setting on the control panel      */
     int row;
     int column;
     void *value;
     int type;
     int lowest;
     int highest;
};

struct game_config {                    /* HVSTW.CFG                             */
     unsigned game_id;                  /* changes when the game is started over */
     unsigned sectors;
     char other1;
     unsigned ships;
     char other2[4];
     unsigned planets;
     char other3;
     int turns;
     char other4[15];
     int colonists;
     char other5[8];
     char planet_max;
     char other6[34];
     unsigned ferrenghal;
     int stardock;
     int class0[CLASS0_PORTS];
     char other7[14];
     char ferrenghi_skittish;
     char alien_skittish;
     char other8[7];
     int photon_time;
     int cloak_failure;
     char navhaz_decay;
     char other9[4];
     int port_regen;
     char other10[35];
};

struct sector {                         /* HVSTWSEC.D8A                          */
     int number;
     char other1[2];
     char beacon[41];
     int warp[SECTOR_WARPS];
     int port;
     char navhaz;
     long fighters;
     int fighter_owner;
     char mines;
     char limpets;
     char other2[6];
     int mine_owner;
     char other3[15];
};

struct port {                           /* HVSTWPOR.DAT                          */
     int number;
     int sector;
     char other[136];
};

struct ferrenghi {                      /* HVSTWFER.DAT                          */
     char other[66];
     int sector;
     int ship[3];
     int mood;
};

struct planet {                         /* HVSTWPLN.DAT                          */
     int number;
     unsigned sector;
     char name[41];
     char owner[34];
     long fuel_colonists;
     long organics_colonists;
     long equipment_colonists;
     long fuel;
     long organics;
     long equipment;
     long fighters;
     char transporter;
     char atmosphere_cannon;
     char sector_cannon;
     char citadel;
     char planet_class;
     char other1[2];
     int fighter_owner;
     int shields;
     char other2[30];
     char interdictor;
     char other3[11];
};

struct sector_map {                     /* what each sector holds                */
     int port[SECTORS_MAX];
     int fighters[SECTORS_MAX];
     int mines[SECTORS_MAX];
     int navhaz[SECTORS_MAX];
};
