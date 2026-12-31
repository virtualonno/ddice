/* Consecutive board state and AI routines; original outer unit bounds remain open. */
#include "dd/board.h"
#include "dd/main_config.h"
#include "dd/dice.h"
#include "dd/state.h"
#include <stdlib.h>
#include "dd/game_state.h"
#include "dd/resource.h"
static struct AI_STATE ai_state;
static int ai_ids[5];
static int board_values[11][11], board_occupancy[11][11], board_orientation_codes[11][11];
static int board_die_indices[11][11], board_age[11][11];
static int ai_die_columns[100], ai_die_rows[100], ai_die_orientation_codes[100], ai_die_states[100];
static int ai_player_columns[5], ai_player_rows[5], ai_player_die_indices[5];
static int ai_decisions[10], ai_scores[10], ai_candidate_face_values[10];

void project_and_sort_all_board_cells(GsOT *ot)
{
    project_board_cells();sort_all_board_cells(ot);
}
void prepare_and_sort_board_squares(GsOT *ot)
{
    int x,y;
    project_board_cells();
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value!=4) {
            if((unsigned)player_config->theme<9)GsSortPoly(&board_squares[y][x].small,ot,board_squares[y][x].depth);
            else GsSortPoly(&board_squares[y][x].surface.large,ot,board_squares[y][x].depth);
        }
    }
}
void sort_board_squares(GsOT *ot)
{
    int x,y;
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value!=4) {
            if((unsigned)player_config->theme<9)GsSortPoly(&board_squares[y][x].small,ot,board_squares[y][x].depth);
            else GsSortPoly(&board_squares[y][x].surface.large,ot,board_squares[y][x].depth);
        }
    }
}
/* Reset AI position history and seed each player's direction key. Random choices 0, 1, 2 and 3 select up, down, left and right respectively. */
void initialize_board_ai(void)
{
    int i;
    for(i=0;i<5;i++) {
        ai_state.negative[0][i]=ai_state.negative[1][i]=-1;
        ai_state.negative[2][i]=ai_state.negative[3][i]=-2;
        ai_state.negative[4][i]=ai_state.negative[5][i]=-3;
        ai_state.negative[6][i]=ai_state.negative[7][i]=-4;
        switch(rand()%4) {
        case 0:ai_state.direction[i]=0x1000;break;
        case 1:ai_state.direction[i]=0x4000;break;
        case 2:ai_state.direction[i]=0x8000;break;
        case 3:ai_state.direction[i]=0x2000;break;
        }
    }
    if(ginfo.mode==GAME_MODE_WARS) {
        if((players[1].cpu && players[2].cpu && players[3].cpu && players[4].cpu && players[0].wins>=2)
            ||(players[0].cpu && players[2].cpu && players[3].cpu && players[4].cpu)) {
            ai_ids[0]=6;ai_ids[1]=7;ai_ids[2]=8;ai_ids[3]=9;ai_ids[4]=10;
        } else {
            ai_ids[0]=1;ai_ids[1]=2;ai_ids[2]=3;ai_ids[3]=4;ai_ids[4]=5;
        }
    } else {ai_ids[0]=15;ai_ids[1]=15;}
    refresh_ai_board();
}
int select_player_ai_id(int n,int value)
{
    if(ginfo.mode==GAME_MODE_WARS) {
        if(value==30 && players[0].wins>=2)return n+6;
        if(value==29)return n+6;
        return n+1;
    }
    if(value>=3)return 18;
    if(value==2)return 17;
    if(value==1)return 16;
    if(value==0)return 15;
    if(value==-1)return 14;
    if(value==-2)return 13;
    if(value< -2)return 12;
}
void assign_multiplayer_ai_ids(void)
{
    int i;
    if((players[1].cpu && players[2].cpu && players[3].cpu && players[4].cpu && players[0].wins>=2)
        ||(players[0].cpu && players[2].cpu && players[3].cpu && players[4].cpu)) {
        ai_ids[0]=6;ai_ids[1]=7;ai_ids[2]=8;ai_ids[3]=9;ai_ids[4]=10;
    } else {
        ai_ids[0]=1;ai_ids[1]=2;ai_ids[2]=3;ai_ids[3]=4;ai_ids[4]=5;
    }
    for(i=0;i<5;i++)if(players[i].cpu)players[i].cpu=ai_ids[i];
}
void update_board_ai(void)
{
    int i;
    for(i=0;i<player_config->player_count;i++)if(players[i].cpu)update_player_ai(i,players[i].cpu);
    if(ginfo.mode==GAME_MODE_WARS) {
        if(display_state.speed>=6*SPEED_MIN-2 && players[ginfo.frame%5].active<=0) {
            i=rand()%5;
            if(players[i].cpu)run_ai_strategy(i,players[i].cpu);
        }
        if(ginfo.frame%5==4)refresh_ai_board();
    } else if(ginfo.frame%5==0)refresh_ai_board();
}

/* PLAYER_CONFIG's established first fields are the board dimensions here. */

int ai_cell_has_rollable_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == 0;
}
int ai_cell_has_sinking_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == -1;
}
int ai_cell_has_rising_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == -2;
}
int ai_cell_has_no_die_index(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_die_indices[y][x] < 0;
}
int ai_cell_in_bounds(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return 1;
}
/* Reject off-board cells and sinking dice older than four seconds; cells without a die are enterable. */
int ai_can_enter_cell(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    if(board_die_indices[y][x] < 0) return 1;
    if(board_occupancy[y][x] == -1 && board_age[y][x] >= (4*VIDEO_HZ+1)) return 0;
    return 1;
}
int ai_cell_has_nonzero_occupancy(int x, int y)
{
    return board_occupancy[y][x] != 0;
}
/* Temporary recovered view: keep the shared PLAYER_STATE declaration intact. */
int player_has_face_value(int n, int value)
{
    int i;
    for(i=1;i<7;i++) {
        if(players[n].mode_counters[i] == value) return 1;
        if(players[n].mode_counters[i] == -value) return 1;
    }
    return 0;
}
/* Exclude ones and face values already present in either sign in the player's six tracked entries. */
int ai_can_target_face_value(int n, int value)
{
    int i;
    if(value==1) return 0;
    for(i=1;i<7;i++) {
        if(players[n].mode_counters[i] == value) return 0;
        if(players[n].mode_counters[i] == -value) return 0;
    }
    return 1;
}

const int step_x[5] = { 0, 1, 0, -1, 0 }, step_y[5] = { 1, 0, -1, 0, 0 };

/* Predict the upward face after a roll. Board directions 0, 1, 2 and 3 step along +Y, +X, -Y and -X respectively; opposite faces sum to seven. */
static int predict_die_top_after_roll(int n, int direction)
{
    switch(direction) {
    case AI_DIR_UP:return ai_die_orientation_codes[n]%1000/100;
    case AI_DIR_RIGHT:return 7-ai_die_orientation_codes[n]%100/10;
    case AI_DIR_DOWN:return 7-ai_die_orientation_codes[n]%1000/100;
    case AI_DIR_LEFT:return ai_die_orientation_codes[n]%100/10;
    }
}
/* Count the seed and its orthogonally connected neighbors of the requested value, stopping at ten. The seed itself need not already show that value. */
int count_ai_face_cluster(int x, int y, int value)
{
    int xs[10],ys[10];
    int count=1, i,j,k,nx,ny;
    xs[0]=x;ys[0]=y;
    for(i=0;i<count;i++) {
        for(j=0;j<4;j++) {
            nx=xs[i]+step_x[j];ny=ys[i]+step_y[j];
            if(get_board_value_or_zero(nx,ny)==value) {
                for(k=0;k<count;k++) if(xs[k]==nx && ys[k]==ny) break;
                if(k==count) {
                    xs[count]=nx;ys[count]=ny;
                    count++;
                    if(count==10) return count;
                }
            }
        }
    }
    return count;
}
int find_direction_to_zero_board_value(int x, int y, int value)
{
    int xs[10],ys[10],directions[10];
    /* The original reads this uninitialised stack local, not the query result. */
    int type;
    int count=1, i,j,k,nx,ny;
    xs[0]=x;ys[0]=y;directions[0]=-1;
    for(i=0;i<count;i++) {
        for(j=0;j<4;j++) {
            nx=xs[i]+step_x[j];ny=ys[i]+step_y[j];
            get_board_value_or_zero(nx,ny);
            if(type==value) {
                for(k=0;k<count;k++) if(xs[k]==nx && ys[k]==ny) break;
                if(k==count) {
                    xs[count]=nx;ys[count]=ny;
                    if(i==0) directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) return -1;
                }
            } else if(get_board_value_or_zero(nx,ny)==0) {
                if(i==0) return j;
                return directions[i];
            }
        }
    }
    return -1;
}

/* ai_state.direction is the recovered AI_STATE prefix above. */

int get_board_value_or_zero(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_values[y][x];
}
/* Decode directional masks 0x1000, 0x2000, 0x4000 and 0x8000 as steps 0 (+Y), 1 (+X), 2 (-Y) and 3 (-X). Other masks select 4 (no movement). */
int get_ai_direction_index(int n)
{
    switch(ai_state.direction[n]) {
    case 0x1000: return 0;
    case 0x2000: return 1;
    case 0x4000: return 2;
    case 0x8000: return 3;
    default: return 4;
    }
}
/* Reverse board steps 0 (+Y) and 2 (-Y), or 1 (+X) and 3 (-X). Other inputs return 4 (no movement). */
int opposite_board_direction(int direction)
{
    switch(direction) {
    case AI_DIR_UP:return 2;
    case AI_DIR_RIGHT:return 3;
    case AI_DIR_DOWN:return 0;
    case AI_DIR_LEFT:return 1;
    default:return 4;
    }
}
int choose_ai_direction_toward_cell(int n, int x, int y)
{
    if(rand() & 1) {
        if(y < ai_player_rows[n]) return 2;
        if(y > ai_player_rows[n]) return 0;
    }
    if(x < ai_player_columns[n]) return 3;
    if(x > ai_player_columns[n]) return 1;
    if(y < ai_player_rows[n]) return 2;
    if(y > ai_player_rows[n]) return 0;
    return 4;
}
static int choose_ai_die_approach_direction(int n, int x, int y, int direction)
{
    if(direction==AI_DIR_UP || direction==AI_DIR_DOWN) {
        if(ai_player_columns[n]==x) {
            if(y < ai_player_rows[n] && direction==AI_DIR_UP) return 2;
            if(y > ai_player_rows[n] && direction==AI_DIR_DOWN) return 0;
            if(ai_player_rows[n] > player_config->depth / 2) return 3;
            else return 1;
        }
        if(y < ai_player_rows[n]) return 2;
        if(y > ai_player_rows[n]) return 0;
        if(x < ai_player_columns[n]) return 3;
        if(x > ai_player_columns[n]) return 1;
    } else {
        if(ai_player_rows[n]==y) {
            if(x < ai_player_columns[n] && direction==AI_DIR_RIGHT) return 3;
            if(x > ai_player_columns[n] && direction==AI_DIR_LEFT) return 1;
            if(ai_player_columns[n] > player_config->width / 2) return 2;
            else return 0;
        }
        if(x < ai_player_columns[n]) return 3;
        if(x > ai_player_columns[n]) return 1;
        if(y < ai_player_rows[n]) return 2;
        if(y > ai_player_rows[n]) return 0;
    }
    return 4;
}
int find_player_with_max_active(void)
{
    int n=0, i;
    for(i=1;i<5;i++) if(players[n].active <= players[i].active) n=i;
    return n;
}
int find_player_with_min_active(void)
{
    int n=0, i;
    for(i=1;i<5;i++) if(players[n].active >= players[i].active) n=i;
    return n;
}

static void seek_larger_die_cluster(int n,int depth,int minimum,int unused)
{
    int i,x=ai_die_columns[ai_player_die_indices[n]],y=ai_die_rows[ai_player_die_indices[n]],nx,ny,px,py,best_count,best_direction,code=ai_die_orientation_codes[ai_player_die_indices[n]];
    int j,k,qx,qy,value,count;
    if(code<(minimum+1)*1000)best_count=1;
    else best_count=count_ai_face_cluster(x,y,code/1000);
    best_direction=-1;
    for(i=0;i<4;i++) {
        nx=x+step_x[i];ny=y+step_y[i];
        if(ai_can_enter_cell(nx,ny)) {
            value=roll_resource_die(code,i+1)/1000;
            if(value>minimum && board_occupancy[ny][nx]!=0) {
                count=count_ai_face_cluster(nx,ny,value);
                if(count>best_count) {best_count=count;best_direction=i;}
            }
            if(depth>=2)for(j=0;j<4;j++) {
                px=nx+step_x[j];py=ny+step_y[j];
                if(ai_can_enter_cell(px,py) && j!=opposite_board_direction(i)) {
                    if(ai_cell_has_rollable_die(nx,ny))value=predict_die_top_after_roll(board_die_indices[ny][nx],j);
                    else value=roll_resource_die(roll_resource_die(code,i+1),j+1)/1000;
                    if(value>minimum && board_occupancy[py][px]!=0) {
                        count=count_ai_face_cluster(px,py,value);
                        if(count>best_count) {best_count=count;best_direction=i;}
                    }
                    if(depth==3)for(k=0;k<4;k++) {
                        qx=px+step_x[k];qy=py+step_y[k];
                        if(ai_can_enter_cell(qx,qy) && k!=opposite_board_direction(j)) {
                            if(ai_cell_has_rollable_die(px,py))value=predict_die_top_after_roll(board_die_indices[py][px],k);
                            else if(ai_cell_has_rollable_die(nx,ny))value=roll_resource_die(roll_resource_die(board_orientation_codes[ny][nx],i+1),j+1)/1000;
                            else value=roll_resource_die(roll_resource_die(roll_resource_die(code,i+1),j+1),k+1)/1000;
                            if(value>minimum && board_occupancy[qy][qx]!=0) {
                                count=count_ai_face_cluster(qx,qy,value);
                                if(count>best_count) {best_count=count;best_direction=i;}
                            }
                        }
                    }
                }
            }
        }
    }
    if(best_direction>=0 && opposite_board_direction(get_ai_direction_index(n))!=best_direction)latch_ai_direction(n,best_direction);
    else latch_basic_ai_wander_direction(n);
}

static void apply_advanced_ai_age_limited_step(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=get_ai_direction_index(n);
    if(!ai_state.enabled[n] || rand()%12==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]-board_age[y][x]<(4*VIDEO_HZ+1))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}
static void latch_advanced_ai_wander_direction(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=get_ai_direction_index(n);
    if(!ai_state.enabled[n] || rand()%4==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction]))break;
        if(retries++>=5)break;
        direction=rand()%4;
    }
    latch_ai_direction(n,direction);
}
static void apply_advanced_ai_ground_wander(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int direction=get_ai_direction_index(n),retries;
    if(!ai_state.enabled[n] || rand()%10==0)direction=rand()%4;
    ai_state.tries[n]=1;
    retries=0;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]<(4*VIDEO_HZ+1))break;
            if(ai_cell_has_no_die_index(x+2*step_x[direction],y+2*step_y[direction]) && ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction]))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}
static void apply_basic_ai_age_limited_step(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=get_ai_direction_index(n);
    if(!ai_state.enabled[n] || rand()%12==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]-board_age[y][x]<(4*VIDEO_HZ+1))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}
void latch_basic_ai_wander_direction(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=get_ai_direction_index(n);
    if(!ai_state.enabled[n] || rand()%4==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction]))break;
        if(retries++>=5)break;
        direction=rand()%4;
    }
    latch_ai_direction(n,direction);
}
static void apply_basic_ai_ground_wander(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int direction=get_ai_direction_index(n),retries;
    if(!ai_state.enabled[n] || rand()%6==0)direction=rand()%4;
    ai_state.tries[n]=1;
    retries=0;
    for(;;) {
        if(ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]<(4*VIDEO_HZ+1))break;
            if(ai_cell_has_no_die_index(x+2*step_x[direction],y+2*step_y[direction]) && ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction]))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}
static void seek_basic_ai_zero_occupancy_cell(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[10],ys[10],directions[10];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==0) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-1 && board_age[ys[i]][xs[i]]-board_age[y][x]<4*VIDEO_HZ) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) {apply_basic_ai_age_limited_step(n);return;}
                }
            }
        }
    }
    apply_basic_ai_age_limited_step(n);
}
static void seek_advanced_ai_zero_occupancy_cell(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[10],ys[10],directions[10];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==0) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-1 && board_age[ys[i]][xs[i]]-board_age[y][x]<4*VIDEO_HZ) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) {apply_advanced_ai_age_limited_step(n);return;}
                }
            }
        }
    }
    apply_advanced_ai_age_limited_step(n);
}
static void seek_basic_ai_ground_target(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[30],ys[30],directions[30];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==-2 && board_age[y][x]<(4*VIDEO_HZ+1)) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-5) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==30) {apply_basic_ai_ground_wander(n);return;}
                }
            }
        }
    }
    apply_basic_ai_ground_wander(n);
}
static void seek_rising_die_advanced(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[30],ys[30],directions[30];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==-2 && board_age[y][x]<(4*VIDEO_HZ+1)) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-5) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==30) {apply_advanced_ai_ground_wander(n);return;}
                }
            }
        }
    }
    apply_advanced_ai_ground_wander(n);
}

static void seek_high_value_clusters(int n)
{
    int count=0;
    int x=ai_die_columns[ai_player_die_indices[n]],y=ai_die_rows[ai_player_die_indices[n]];
    int best_count,best_direction,best_value,code=ai_die_orientation_codes[ai_player_die_indices[n]];
    int i,j,nx,ny,px,py,value,direction,object,ox,oy;
    if(code<3000)best_count=1;
    else best_count=count_ai_face_cluster(x,y,code/1000);
    best_direction=-1;
    for(i=0;i<4;i++) {
        nx=x+step_x[i];ny=y+step_y[i];
        if(ai_can_enter_cell(nx,ny)) {
            value=roll_resource_die(code,i+1)/1000;
            if(value>=3 && board_occupancy[ny][nx]!=0) {
                count=count_ai_face_cluster(nx,ny,value);
                if(count>best_count) {best_count=count;best_direction=i;best_value=value;}
            }
            for(j=0;j<4;j++) {
                px=nx+step_x[j];py=ny+step_y[j];
                if(ai_can_enter_cell(px,py) && j!=opposite_board_direction(i)) {
                    if(ai_cell_has_rollable_die(nx,ny))value=predict_die_top_after_roll(board_die_indices[ny][nx],j);
                    else value=roll_resource_die(roll_resource_die(code,i+1),j+1)/1000;
                    if(value>=4 && board_occupancy[py][px]!=0) {
                        count=count_ai_face_cluster(px,py,value);
                        if(count>best_count) {best_count=count;best_direction=i;best_value=value;}
                    }
                }
            }
        }
    }
    if(best_direction>=0 && count>=best_value) {latch_ai_direction(n,best_direction);return;}
    for(object=0;object<100;object++) {
        if(ai_die_states[object]==-1) {
            ox=ai_die_columns[object];oy=ai_die_rows[object];
            if(board_age[oy][ox]<(4*VIDEO_HZ+1) && board_values[oy][ox]>=3) {
                direction=choose_ai_direction_toward_cell(n,ai_die_columns[object],ai_die_rows[object]);
                if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
            }
        }
    }
    if(best_direction>=0 && opposite_board_direction(get_ai_direction_index(n))!=best_direction)latch_ai_direction(n,best_direction);
    else latch_basic_ai_wander_direction(n);
}

static void seek_sampled_sinking_die(int n,int period)
{
    int i,direction,x,y;
    for(i=0;i<100;i++) {
        if(ai_die_states[i]==-1 && i%period==0) {
            x=ai_die_columns[i];y=ai_die_rows[i];
            if(board_age[y][x]<(4*VIDEO_HZ+1) && board_values[y][x]!=1) {
                direction=choose_ai_direction_toward_cell(n,ai_die_columns[i],ai_die_rows[i]);
                if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
            }
        }
    }
    seek_larger_die_cluster(n,1,1,1);
}
void prefer_rolling_one(int n,int search)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int value=ai_die_orientation_codes[ai_player_die_indices[n]]/1000;
    int i=0,direction;
    if(value==1) {
        if(rand()&1){latch_basic_ai_wander_direction(n);return;}
        for(;;) {
            direction=rand()%4;
            if(ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction])==1)break;
            i++;
            if(i>=3)break;
        }
        if(i==4){latch_basic_ai_wander_direction(n);return;}
        latch_ai_direction(n,direction);
        return;
    }
    for(i=0;i<4;i++) {
        if(predict_die_top_after_roll(ai_player_die_indices[n],i)==1 && ai_cell_has_no_die_index(x+step_x[i],y+step_y[i]) && i!=opposite_board_direction(get_ai_direction_index(n))) {
            latch_ai_direction(n,i);return;
        }
    }
    if(!search)latch_basic_ai_wander_direction(n);
    else seek_larger_die_cluster(n,1,2,1);
}

void choose_partial_cluster_move(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n],neighbor_value;
    int value=ai_die_orientation_codes[ai_player_die_indices[n]]/1000;
    int best=count_ai_face_cluster(x,y,value),direction=AI_DIR_UNSET,i,nx,ny,count;
    if(best==1) {
        for(i=0;i<4;i++) {
            nx=x+step_x[i];ny=y+step_y[i];
            /* Original compares this uninitialised local before the next count. */
            if(ai_can_enter_cell(nx,ny) && neighbor_value>=3 && board_occupancy[ny][nx]!=0) {
                count=count_ai_face_cluster(nx,ny,neighbor_value);
                if(best<count && count<neighbor_value) {best=count;direction=i;}
            }
        }
        if(direction<AI_DIR_UP || opposite_board_direction(get_ai_direction_index(n))==direction)goto fallback;
    } else {
        if(rand()&1)goto fallback;
        for(i=0;i<3;i++) {
            direction=rand()%4;
            if(ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction])==1)break;
        }
        if(i==3)goto fallback;
    }
    latch_ai_direction(n,direction);return;
fallback:
    latch_basic_ai_wander_direction(n);
}

/* Consecutive pursuit routines. Private inline helpers reproduce the earlier
 * board helpers' observed inlining until the whole original unit is joined. */

static void pursue_ground_players_or_build_cluster(int n)
{
    static int visited[5]={0};
    static int cursor=0;
    int i,other,direction;
    for(i=0;i<5;i++) {
        other=i+cursor;if(other>=5)other-=5;
        if(ai_player_die_indices[other]>=0 && ai_die_states[ai_player_die_indices[other]]==0)visited[other]=0;
        if(ai_player_columns[n]==ai_player_columns[other] && ai_player_rows[n]==ai_player_rows[other] && ai_player_die_indices[other]<0) {
            visited[other]=1;
            cursor++;if(cursor>=5)cursor=0;
        }
        if(find_player_with_max_active()==other)visited[other]=0;
        if(visited[other]==0 && ai_player_die_indices[other]<0 && players[other].active>0) {
            direction=choose_ai_direction_toward_cell(n,ai_player_columns[other],ai_player_rows[other]);
            if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
        }
    }
    choose_partial_cluster_move(n);
}
static void pursue_ground_players_or_roll_one(int n,int avoid_smallest)
{
    static int visited[5]={0};
    static int cursor=0;
    int i,other,direction;
    for(i=0;i<5;i++) {
        other=i+cursor;if(other>=5)other-=5;
        if(ai_player_die_indices[other]>=0)visited[other]=0;
        if(ai_player_die_indices[other]>=0 && ai_die_states[ai_player_die_indices[other]]==0)visited[other]=0;
        if(ai_player_columns[n]==ai_player_columns[other] && ai_player_rows[n]==ai_player_rows[other] && ai_player_die_indices[other]<0) {
            cursor++;if(cursor>=5)cursor=0;
            if(!avoid_smallest && find_player_with_min_active()==other)visited[other]=1;
        }
        if(visited[other]==0 && ai_player_die_indices[other]<0 && players[other].active>0) {
            direction=choose_ai_direction_toward_cell(n,ai_player_columns[other],ai_player_rows[other]);
            if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
        }
    }
    prefer_rolling_one(n,avoid_smallest);
}

/* Consecutive direction setters; containing original-unit bounds are open. */

void apply_ai_direction(int n,int direction)
{
    int key;
    switch(direction) {
    case AI_DIR_UP:key=0x1000;break;
    case AI_DIR_RIGHT:key=0x2000;break;
    case AI_DIR_DOWN:key=0x4000;break;
    case AI_DIR_LEFT:key=0x8000;break;
    default:key=0;break;
    }
    ai_state.direction[n]=key;
    players[n].history[0]=key;
}
/* Queue a board direction while retaining the current directional button mask for the player. */
void latch_ai_direction(int n,int direction)
{
    ai_state.latched[n]=direction;
    players[n].history[0]=ai_state.direction[n];
}

/* Snapshot die positions and orientations at their projected destinations, then resolve each player's board position from the supporting die or player coordinates. */
void refresh_ai_board(void)
{
    int x,y,i,j,state,value;
    for(x=0;x<player_config->width;x++)for(y=0;y<player_config->width;y++) {
        board_values[y][x]=board_occupancy[y][x]=0;
        board_age[y][x]=0;
        board_occupancy[y][x]=-5;
        board_die_indices[y][x]=-1;
    }
    for(i=0;i<100;i++) {
        state=dice_pool[i].state;
        if(state>0) {
            x=dice_pool[i].column+step_x[state-1];
            y=dice_pool[i].row+step_y[state-1];
            value=roll_resource_die(dice_pool[i].orientation_code,state);
            board_orientation_codes[y][x]=value;
            board_values[y][x]=value/1000;
            board_occupancy[y][x]=state;
            board_die_indices[y][x]=i;
            board_age[y][x]=8*VIDEO_HZ;
        } else {
            x=dice_pool[i].column;y=dice_pool[i].row;
            value=dice_pool[i].orientation_code;
            if(state>=-2) {
                board_orientation_codes[y][x]=value;
                board_values[y][x]=value/1000;
                board_occupancy[y][x]=state;
                board_die_indices[y][x]=i;
                board_age[y][x]=dice_pool[i].timer;
            }
        }
        ai_die_columns[i]=x;ai_die_rows[i]=y;ai_die_orientation_codes[i]=value;ai_die_states[i]=state;
    }
    for(j=0;j<5;j++) {
        if(players[j].ridden_die_index<0) {
            ai_player_die_indices[j]=-1;
            ai_player_columns[j]=players[j].column;
            ai_player_rows[j]=players[j].row;
        } else {
            ai_player_die_indices[j]=players[j].ridden_die_index;
            ai_player_columns[j]=ai_die_columns[ai_player_die_indices[j]];
            ai_player_rows[j]=ai_die_rows[ai_player_die_indices[j]];
        }
    }
}

/* Spread strategy searches across a five-frame cycle and apply latched movement after the delay when the supporting die permits it. */
void update_advanced_ai(int n,int mode)
{
    static int search_depth=1;
    int x,y;
    if(rand()%1800==0) {apply_ai_direction(n,rand()%4);return;}
    if(ai_state.timer[n]>0)ai_state.timer[n]++;
    if(ai_player_die_indices[n]<0) {
        if(ai_state.timer[n]>=10) {
            apply_ai_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    } else {
        if(ai_state.timer[n]>=10 && dice_pool[ai_player_die_indices[n]].state==DIE_STATE_STANDING) {
            apply_ai_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    }
    if(ginfo.frame%5==1) {
        ai_decisions[3]=-1;
        if(mode>=14)seek_one_roll(n);
        search_depth=1;
        if(mode==15 || mode==16)search_depth=2;
        if(mode==17 || mode==18)search_depth=3;
    } else if(ginfo.frame%5==2) {
        ai_decisions[5]=-1;
        if(mode==13)pursue_active_player(n,0);
        if(mode==16)pursue_active_player(n,0);
        if(mode==17)pursue_active_player(n,0);
        if(mode==18)pursue_active_player(n,1);
        evaluate_ai_roll_paths(n,0,search_depth);
    } else if(ginfo.frame%5==3) {evaluate_ai_roll_paths(n,1,search_depth);
    } else if(ginfo.frame%5==4) {
        ai_decisions[2]=-1;
        if(mode==18)seek_cluster_completion(n,0);
    } else {
        if(mode==18)seek_cluster_completion(n,1);
        if(ai_player_die_indices[n]<0) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            seek_rising_die_advanced(n);return;
        }
        if(ai_die_states[ai_player_die_indices[n]]==-1) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            seek_advanced_ai_zero_occupancy_cell(n);return;
        }
        if(ai_player_columns[n]!=ai_state.negative[0][n] || ai_player_rows[n]!=ai_state.negative[1][n]) {
            ai_state.negative[0][n]=ai_player_columns[n];ai_state.negative[1][n]=ai_player_rows[n];ai_state.timer[n]=1;
        }
        select_ai_direction(n);
        x=ai_player_columns[n]+step_x[get_ai_direction_index(n)];
        y=ai_player_rows[n]+step_y[get_ai_direction_index(n)];
        if(!ai_cell_in_bounds(x,y) && ai_state.timer[n]==0)apply_ai_direction(n,rand()%4);
        else if(board_occupancy[y][x]==-1 && board_age[y][x]>=(4*VIDEO_HZ+1) && ai_state.timer[n]==0)apply_ai_direction(n,rand()%4);
    }
    players[n].history[0]=ai_state.direction[n];
}
/* Prefer shorter completing rolls, then special strategy candidates and non-reversing fallback rolls. */
void select_ai_direction(int n)
{
    if(ai_scores[0]<ai_scores[1]) {
        if(ai_decisions[0]!=-1) {latch_ai_direction(n,ai_decisions[0]);return;}
    } else {
        if(ai_decisions[1]!=-1) {latch_ai_direction(n,ai_decisions[1]);return;}
    }
    if(ai_decisions[2]!=-1) {latch_ai_direction(n,ai_decisions[2]);return;}
    else if(ai_decisions[3]!=-1) {latch_ai_direction(n,ai_decisions[3]);return;}
    else if(ai_decisions[5]!=-1) {latch_ai_direction(n,ai_decisions[5]);return;}
    if(ai_scores[6]<ai_scores[7]) {
        if(ai_decisions[6]!=-1 && ai_decisions[6]!=opposite_board_direction(get_ai_direction_index(n))) {
            latch_ai_direction(n,ai_decisions[6]);return;
        }
    } else {
        if(ai_decisions[7]!=-1 && ai_decisions[7]!=opposite_board_direction(get_ai_direction_index(n))) {
            latch_ai_direction(n,ai_decisions[7]);return;
        }
    }
    latch_advanced_ai_wander_direction(n);
}
/* Evaluate up to three rolls from the selected pair of starting directions. Record completing paths separately from moves that enlarge a matching cluster. */
void evaluate_ai_roll_paths(int n,int axis,int depth)
{
    int best_direction,best_count,x,y,nx,ny,px,py,qx,qy,best_depth=0,best_value=0,code;
    int i,j,k,value,count;
    ai_decisions[axis]=ai_decisions[axis+6]=-1;
    ai_candidate_face_values[axis]=ai_candidate_face_values[axis+6]=0;
    ai_scores[axis]=ai_scores[axis+6]=15;
    if(ai_player_die_indices[n]<0)return;
    code=ai_die_orientation_codes[ai_player_die_indices[n]];x=ai_player_columns[n];y=ai_player_rows[n];
    value=code/1000;
    best_count=count_ai_face_cluster(x,y,value);
    if(value==1)best_count=1;
    best_direction=-1;
    for(i=axis*2;i<axis*2+2;i++) {
        nx=x+step_x[i];ny=y+step_y[i];
        if(ai_can_enter_cell(nx,ny)) {
            value=roll_resource_die(code,i+1)/1000;
            if(ai_can_target_face_value(n,value) && board_occupancy[ny][nx]!=0) {
                count=count_ai_face_cluster(nx,ny,value);
                if(count>=value) {
                    ai_decisions[axis]=i;ai_scores[axis]=1;ai_candidate_face_values[axis]=value;return;
                }
                if(count>best_count) {best_count=count;best_direction=i;best_depth=1;best_value=value;}
            }
            if(depth>=2)for(j=0;j<4;j++) {
                px=nx+step_x[j];py=ny+step_y[j];
                if(ai_can_enter_cell(px,py) && j!=opposite_board_direction(i)) {
                    if(ai_cell_has_rollable_die(nx,ny))value=predict_die_top_after_roll(board_die_indices[ny][nx],j);
                    else value=roll_resource_die(roll_resource_die(code,i+1),j+1)/1000;
                    if(ai_can_target_face_value(n,value) && board_occupancy[py][px]!=0) {
                        count=count_ai_face_cluster(px,py,value);
                        if(count>=value) {ai_decisions[axis]=i;ai_scores[axis]=2;ai_candidate_face_values[axis]=value;}
                        else if(count>best_count) {best_count=count;best_direction=i;best_depth=2;best_value=value;}
                    }
                    if(depth==3)for(k=0;k<4;k++) {
                        qx=px+step_x[k];qy=py+step_y[k];
                        if(ai_can_enter_cell(qx,qy) && k!=opposite_board_direction(j)) {
                            if(ai_cell_has_rollable_die(px,py))value=predict_die_top_after_roll(board_die_indices[py][px],k);
                            else if(ai_cell_has_rollable_die(nx,ny))value=roll_resource_die(roll_resource_die(board_orientation_codes[ny][nx],i+1),j+1)/1000;
                            else value=roll_resource_die(roll_resource_die(roll_resource_die(code,i+1),j+1),k+1)/1000;
                            if(ai_can_target_face_value(n,value) && board_occupancy[qy][qx]!=0) {
                                count=count_ai_face_cluster(qx,qy,value);
                                if(count>=value && ai_scores[axis]>3) {ai_decisions[axis]=i;ai_scores[axis]=3;ai_candidate_face_values[axis]=value;}
                                else if(count>best_count) {best_count=count;best_direction=i;best_depth=3;best_value=value;}
                            }
                        }
                    }
                }
            }
        }
    }
    if(ai_decisions[axis]==-1) {
        ai_decisions[axis+6]=best_direction;ai_scores[axis+6]=best_depth;ai_candidate_face_values[axis+6]=best_value;
    }
}

/* Search one partition of the dice pool for a roll that can extend a nearly complete matching cluster. */
void seek_cluster_completion(int n,int alternate)
{
    int i,j,k,x,y,nx,ny,value,count;
    if(!alternate) {ai_decisions[2]=-1;ai_scores[2]=0;}
    else if(ai_decisions[2]!=-1)return;
    for(i=0;i<100;i++) {
        if(!alternate) {if(i%3==0)continue;}
        else {if(i%3!=0)continue;}
        if(ai_die_states[i]!=-1)continue;
        x=ai_die_columns[i];y=ai_die_rows[i];value=board_values[y][x];
        count=1;
        if(value!=1 || !player_has_face_value(n,value))count=count_ai_face_cluster(x,y,value);
        if(count==1 || count<value-1)continue;
        for(j=0;j<4;j++) {
            if(ai_cell_has_no_die_index(x+step_x[j],y+step_y[j])) {
                for(k=0;k<4;k++) {
                    nx=x+step_x[j]+step_x[k];ny=y+step_y[j]+step_y[k];
                    if(ai_cell_has_rollable_die(nx,ny) && predict_die_top_after_roll(board_die_indices[ny][nx],opposite_board_direction(k))==value) {
                        if(ai_player_columns[n]!=nx || ai_player_rows[n]!=ny) {
                            ai_decisions[2]=choose_ai_die_approach_direction(n,nx,ny,k);
                            ai_scores[2]=value;
                            return;
                        }
                    }
                }
            }
        }
    }
}

/* Record a pursuit direction while the active player is off a die and has not already been reached. */
int pursue_active_player(int n,int set)
{
    static int reached=0;
    if(ai_player_die_indices[active_player]>=0)reached=0;
    if(ai_player_columns[n]==ai_player_columns[active_player] && ai_player_rows[n]==ai_player_rows[active_player])reached=1-set;
    else if(reached==0 && ai_player_die_indices[active_player]<0 && players[active_player].mode_counters[1])
        ai_decisions[5]=choose_ai_direction_toward_cell(n,ai_player_columns[active_player],ai_player_rows[active_player]);
}
/* Find a stationary die that can roll a one into a vacant cell beside a die in state -1. */
int seek_one_roll(int n)
{
    int count=0,i,j,k,x,y,nx,ny;
    ai_decisions[3]=-1;ai_scores[3]=0;
    if(player_has_face_value(n,1))return;
    for(i=0;i<100;i++)if(ai_die_orientation_codes[i]/1000==1 && ai_die_states[i]==0)count++;
    if(count==0)return;
    for(i=0;i<100;i++) {
        if(ai_die_states[i]==-1) {
            x=ai_die_columns[i];y=ai_die_rows[i];
            for(j=0;j<4;j++) {
                if(ai_cell_has_no_die_index(x+step_x[j],y+step_y[j])) {
                    for(k=0;k<4;k++) {
                        nx=x+step_x[j]+step_x[k];ny=y+step_y[j]+step_y[k];
                        if(ai_cell_has_rollable_die(nx,ny) && predict_die_top_after_roll(board_die_indices[ny][nx],opposite_board_direction(k))==1) {
                            if(ai_player_columns[n]!=nx || ai_player_rows[n]!=ny)ai_decisions[3]=choose_ai_die_approach_direction(n,nx,ny,k);
                            else ai_decisions[3]=opposite_board_direction(k);
                            return;
                        }
                    }
                }
            }
        }
    }
}
/* Schedule basic strategy decisions by player slot, maintain movement history and dispatch advanced modes separately. */
int update_player_ai(int n,int mode)
{
    int x,y;
    if(mode>=11) {update_advanced_ai(n,mode);return;}
    if(rand()%900==0) {apply_ai_direction(n,rand()%4);return;}
    if(players[n].active<=0)return;
    if(ai_state.timer[n]>0)ai_state.timer[n]++;
    if(ai_player_die_indices[n]<0) {
        if(ai_state.timer[n]>=3) {
            apply_ai_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    } else {
        if(ai_state.timer[n]>=3 && dice_pool[ai_player_die_indices[n]].state==DIE_STATE_STANDING) {
            apply_ai_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    }
    if(ginfo.frame%5==n) {
        if(ai_player_die_indices[n]<0) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            seek_basic_ai_ground_target(n);return;
        }
        if(ai_die_states[ai_player_die_indices[n]]==-1) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            seek_basic_ai_zero_occupancy_cell(n);return;
        }
        if(ai_player_columns[n]!=ai_state.negative[0][n] || ai_player_rows[n]!=ai_state.negative[1][n]) {
            ai_state.negative[6][n]=ai_state.negative[4][n];ai_state.negative[7][n]=ai_state.negative[5][n];
            ai_state.negative[4][n]=ai_state.negative[2][n];ai_state.negative[5][n]=ai_state.negative[3][n];
            ai_state.negative[2][n]=ai_state.negative[0][n];ai_state.negative[3][n]=ai_state.negative[1][n];
            ai_state.negative[0][n]=ai_player_columns[n];ai_state.negative[1][n]=ai_player_rows[n];ai_state.timer[n]=1;
        }
        if(mode==1)seek_high_value_clusters(n);
        if(mode==2)seek_sampled_sinking_die(n,10);
        if(mode==3)seek_larger_die_cluster(n,2,2,2);
        if(mode==4)pursue_ground_players_or_roll_one(n,0);
        if(mode==5)pursue_ground_players_or_build_cluster(n);
        if(mode==6)seek_high_value_clusters(n);
        if(mode==7)seek_sampled_sinking_die(n,1);
        if(mode==8)seek_larger_die_cluster(n,2,2,2);
        if(mode==9)pursue_ground_players_or_roll_one(n,1);
        if(mode==10)pursue_ground_players_or_build_cluster(n);
        x=ai_player_columns[n]+step_x[get_ai_direction_index(n)];
        y=ai_player_rows[n]+step_y[get_ai_direction_index(n)];
        if(!ai_cell_in_bounds(x,y) && ai_state.timer[n]==0)apply_ai_direction(n,rand()%4);
        else if(board_occupancy[y][x]==-1 && board_age[y][x]>=(4*VIDEO_HZ+1) && ai_state.timer[n]==0)apply_ai_direction(n,rand()%4);
        if(ai_state.negative[6][n]==ai_state.negative[2][n] && ai_state.negative[7][n]==ai_state.negative[3][n]
            && ai_state.negative[4][n]==ai_state.negative[0][n] && ai_state.negative[5][n]==ai_state.negative[1][n]
            && ai_state.negative[6][n]==ai_player_columns[n] && ai_state.negative[7][n]==ai_player_rows[n])latch_ai_direction(n,rand()%4);
    }
    players[n].history[0]=ai_state.direction[n];
}
/* Dispatch the selected basic strategy, giving movement off the ground or a sinking die priority. */
void run_ai_strategy(int n,int mode)
{
    if(players[n].active<=0)return;
    if(ai_player_die_indices[n]<0) {
        ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        seek_basic_ai_ground_target(n);return;
    }
    if(ai_die_states[ai_player_die_indices[n]]==-1) {
        ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        seek_basic_ai_zero_occupancy_cell(n);return;
    }
    if(mode==1)seek_high_value_clusters(n);
    if(mode==2)seek_sampled_sinking_die(n,10);
    if(mode==3)seek_larger_die_cluster(n,2,2,2);
    if(mode==4)pursue_ground_players_or_roll_one(n,0);
    if(mode==5)pursue_ground_players_or_build_cluster(n);
    if(mode==6)seek_high_value_clusters(n);
    if(mode==7)seek_sampled_sinking_die(n,1);
    if(mode==8)seek_larger_die_cluster(n,2,2,2);
    if(mode==9)pursue_ground_players_or_roll_one(n,1);
    if(mode==10)pursue_ground_players_or_build_cluster(n);
}
