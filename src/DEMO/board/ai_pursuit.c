/* Board state and computer-player control in the older snapshot. */
#include "dd/board.h"
#include "dd/state.h"
#include <stdlib.h>
#include "dd/dice.h"
#include "dd/game_state.h"
#include "dd/resource.h"

void latch_advanced_ai_wander_direction(int);

void project_and_sort_all_board_cells(GsOT *ot)
{
    demo_project_board_cells();
    sort_all_board_cells(ot);
}

/* Board polys share the older 108-byte cell stride. */
void project_and_sort_demo_board_tiles(GsOT *ot)
{
    int x,y;
    demo_project_board_cells();
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value!=4) {
            if((unsigned)player_config->theme<9)GsSortPoly(&board_squares[y][x].small,ot,(unsigned short)board_squares[y][x].depth);
            else GsSortPoly(&board_squares[y][x].surface.textured,ot,(unsigned short)board_squares[y][x].depth);
        }
    }
}

void sort_demo_board_tiles(GsOT *ot)
{
    int x,y;
    for(y=0;y<player_config->depth;y++)for(x=0;x<player_config->width;x++) {
        if(board_squares[y][x].value!=4) {
            if((unsigned)player_config->theme<9)GsSortPoly(&board_squares[y][x].small,ot,(unsigned short)board_squares[y][x].depth);
            else GsSortPoly(&board_squares[y][x].surface.textured,ot,(unsigned short)board_squares[y][x].depth);
        }
    }
}

static struct AI_STATE ai_state;
static int ai_ids[5];
static int board_values[11][11], board_occupancy[11][11], ai_cell_orientation_codes[11][11];
static int ai_cell_die_indices[11][11], board_age[11][11];
static int ai_die_columns[100], ai_die_rows[100], ai_die_orientation_codes[100], ai_die_states[100];
static int ai_player_columns[5], ai_player_rows[5], ai_player_die_indices[5];
static int ai_decisions[10], ai_scores[10], ai_candidate_face_values[10];

/* Initialize AI coordinate history and strategy IDs, then refresh the board. Random direction cases 0, 1, 2 and 3 select up, down, left and right respectively. */
void initialize_demo_ai_state(void)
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
int select_demo_ai_id(int n,int value)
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

void assign_demo_multiplayer_ai_ids(void)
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

/* Advance computer-controlled players and refresh the AI board every fifth frame, using the multiplayer-specific frame slot when applicable. */
void update_demo_ai_players(void)
{
    int i;
    for(i=0;i<player_config->player_count;i++)if(players[i].cpu)update_player_ai(i,players[i].cpu);
    if(ginfo.mode==GAME_MODE_WARS) {
        if(display_state.speed>=298 && players[ginfo.frame%5].active<=0) {
            i=rand()%5;
            if(players[i].cpu)run_ai_strategy(i,players[i].cpu);
        }
        if(ginfo.frame%5==4)refresh_ai_board();
    } else if(ginfo.frame%5==0)refresh_ai_board();
}

/* Choose a step toward the supplied cell with randomized axis priority, returning 4 when already there. */
static __inline__ int pursue(int n,int x,int y)
{
    if(rand()&1) {
        if(y<ai_player_rows[n])return 2;
        if(y>ai_player_rows[n])return 0;
    }
    if(x<ai_player_columns[n])return 3;
    if(x>ai_player_columns[n])return 1;
    if(y<ai_player_rows[n])return 2;
    if(y>ai_player_rows[n])return 0;
    return 4;
}

int demo_ai_cell_has_rollable_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == 0;
}

int demo_ai_cell_has_sinking_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == -1;
}

int demo_ai_cell_has_rising_die(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_occupancy[y][x] == -2;
}

int demo_ai_cell_has_no_die_index(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return ai_cell_die_indices[y][x] < 0;

}

int demo_ai_cell_in_bounds(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return 1;
}

/* Allow in-bounds roll candidates unless an indexed sinking die has reached age 241. */
int demo_ai_cell_allows_roll_search(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    if(ai_cell_die_indices[y][x] < 0) return 1;
    if(board_occupancy[y][x] == -1 && board_age[y][x] >= 241) return 0;
    return 1;
}

/* Test for nonzero occupancy; callers must supply in-bounds coordinates. */
int demo_ai_cell_lacks_rollable_die(int x,int y)
{
    return board_occupancy[y][x] != 0;
}
/* Temporary recovered view: keep the shared PLAYER_STATE declaration intact. */
int demo_ai_player_has_value(int n, int value)
{
    int i;
    for(i=1;i<7;i++) {
        if(players[n].mode_counters[i] == value) return 1;
        if(players[n].mode_counters[i] == -value) return 1;
    }
    return 0;
}
int ai_player_lacks_non_one_value(int n, int value)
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

/* Return the top face after rolling in direction 0 (+Y), 1 (+X), 2 (-Y) or 3 (-X). Opposite faces sum to seven. */
int ai_die_top_after_roll(int n, int direction)
{
    switch(direction) {
    case AI_DIR_UP:return ai_die_orientation_codes[n]%1000/100;
    case AI_DIR_RIGHT:return 7-ai_die_orientation_codes[n]%100/10;
    case AI_DIR_DOWN:return 7-ai_die_orientation_codes[n]%1000/100;
    case AI_DIR_LEFT:return ai_die_orientation_codes[n]%100/10;
    }
}
int count_ai_value_cluster(int x, int y, int value)
{
    int xs[10],ys[10];
    int count=1, i,j,k,nx,ny;
    xs[0]=x;ys[0]=y;
    for(i=0;i<count;i++) {
        for(j=0;j<4;j++) {
            nx=xs[i]+step_x[j];ny=ys[i]+step_y[j];
            if(ai_board_value_at(nx,ny)==value) {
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
int find_ai_cluster_exit_direction(int x, int y, int value)
{
    int xs[10],ys[10],directions[10];
    /* The original reads this uninitialised stack local, not the query result. */
    int type;
    int count=1, i,j,k,nx,ny;
    xs[0]=x;ys[0]=y;directions[0]=-1;
    for(i=0;i<count;i++) {
        for(j=0;j<4;j++) {
            nx=xs[i]+step_x[j];ny=ys[i]+step_y[j];
            ai_board_value_at(nx,ny);
            if(type==value) {
                for(k=0;k<count;k++) if(xs[k]==nx && ys[k]==ny) break;
                if(k==count) {
                    xs[count]=nx;ys[count]=ny;
                    if(i==0) directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) return -1;
                }
            } else if(ai_board_value_at(nx,ny)==0) {
                if(i==0) return j;
                return directions[i];
            }
        }
    }
    return -1;
}

int ai_board_value_at(int x, int y)
{
    if(x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth) return 0;
    return board_values[y][x];
}

/* Map input masks 0x1000, 0x2000, 0x4000 and 0x8000 to steps 0 (+Y), 1 (+X), 2 (-Y) and 3 (-X). Other masks yield 4 (no step). */
int decode_ai_direction_mask(int n)
{
    switch(ai_state.direction[n]) {
    case 0x1000: return 0;
    case 0x2000: return 1;
    case 0x4000: return 2;
    case 0x8000: return 3;
    default: return 4;
    }
}

/* Reverse the board step: 0 (+Y) pairs with 2 (-Y), and 1 (+X) with 3 (-X). Other inputs yield 4 (no step). */
int opposite_ai_direction(int direction)
{
    switch(direction) {
    case AI_DIR_UP:return 2;
    case AI_DIR_RIGHT:return 3;
    case AI_DIR_DOWN:return 0;
    case AI_DIR_LEFT:return 1;
    default:return 4;
    }
}

int choose_ai_random_axis_step_toward_cell(int n, int x, int y)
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
int choose_ai_roll_setup_step(int n, int x, int y, int direction)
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
int find_player_with_max_active_value(void)
{
    int n=0,i;
    for(i=1;i<5;i++)if(players[n].active<=players[i].active)n=i;
    return n;
}

int find_player_with_min_active_value(void)
{
    int n=0,i;
    for(i=1;i<5;i++)if(players[n].active>=players[i].active)n=i;
    return n;
}

/* Recovered view without changing the established shared player declaration. */

void latch_ai_cluster_growth_move(int n,int depth,int minimum,int unused)
{
    int i,x=ai_die_columns[ai_player_die_indices[n]],y=ai_die_rows[ai_player_die_indices[n]],nx,ny,px,py,best_count,best_direction,code=ai_die_orientation_codes[ai_player_die_indices[n]];
    int j,k,qx,qy,value,count;
    if(code<(minimum+1)*1000)best_count=1;
    else best_count=count_ai_value_cluster(x,y,code/1000);
    best_direction=-1;
    for(i=0;i<4;i++) {
        nx=x+step_x[i];ny=y+step_y[i];
        if(demo_ai_cell_allows_roll_search(nx,ny)) {
            value=roll_resource_die(code,i+1)/1000;
            if(value>minimum && board_occupancy[ny][nx]!=0) {
                count=count_ai_value_cluster(nx,ny,value);
                if(count>best_count) {best_count=count;best_direction=i;}
            }
            if(depth>=2)for(j=0;j<4;j++) {
                px=nx+step_x[j];py=ny+step_y[j];
                if(demo_ai_cell_allows_roll_search(px,py) && j!=opposite_ai_direction(i)) {
                    if(demo_ai_cell_has_rollable_die(nx,ny))value=ai_die_top_after_roll(ai_cell_die_indices[ny][nx],j);
                    else value=roll_resource_die(roll_resource_die(code,i+1),j+1)/1000;
                    if(value>minimum && board_occupancy[py][px]!=0) {
                        count=count_ai_value_cluster(px,py,value);
                        if(count>best_count) {best_count=count;best_direction=i;}
                    }
                    if(depth==3)for(k=0;k<4;k++) {
                        qx=px+step_x[k];qy=py+step_y[k];
                        if(demo_ai_cell_allows_roll_search(qx,qy) && k!=opposite_ai_direction(j)) {
                            if(demo_ai_cell_has_rollable_die(px,py))value=ai_die_top_after_roll(ai_cell_die_indices[py][px],k);
                            else if(demo_ai_cell_has_rollable_die(nx,ny))value=roll_resource_die(roll_resource_die(ai_cell_orientation_codes[ny][nx],i+1),j+1)/1000;
                            else value=roll_resource_die(roll_resource_die(roll_resource_die(code,i+1),j+1),k+1)/1000;
                            if(value>minimum && board_occupancy[qy][qx]!=0) {
                                count=count_ai_value_cluster(qx,qy,value);
                                if(count>best_count) {best_count=count;best_direction=i;}
                            }
                        }
                    }
                }
            }
        }
    }
    if(best_direction>=0 && opposite_ai_direction(decode_ai_direction_mask(n))!=best_direction)latch_ai_direction(n,best_direction);
    else latch_basic_ai_wander_direction(n);
}

/* Prefer an in-bounds step whose destination age exceeds the current age by at most 240. Apply the last direction after five retries. */
void apply_advanced_ai_age_delta_step(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=decode_ai_direction_mask(n);
    if(!ai_state.enabled[n] || rand()%12==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]-board_age[y][x]<241)break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}

void latch_advanced_ai_wander_direction(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=decode_ai_direction_mask(n);
    if(!ai_state.enabled[n] || rand()%4==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction]))break;
        if(retries++>=5)break;
        direction=rand()%4;
    }
    latch_ai_direction(n,direction);
}

static void apply_ai_ground_wander_low_turn_rate(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int direction=decode_ai_direction_mask(n),retries;
    if(!ai_state.enabled[n] || rand()%10==0)direction=rand()%4;
    ai_state.tries[n]=1;
    retries=0;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]<241)break;
            if(demo_ai_cell_has_no_die_index(x+2*step_x[direction],y+2*step_y[direction]) && demo_ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction]))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}

void apply_ai_relative_age_wander_step(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=decode_ai_direction_mask(n);
    if(!ai_state.enabled[n] || rand()%12==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]-board_age[y][x]<241)break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}

void latch_basic_ai_wander_direction(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int retries=0,direction=decode_ai_direction_mask(n);
    if(!ai_state.enabled[n] || rand()%4==0)direction=rand()%4;
    ai_state.tries[n]=1;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction]))break;
        if(retries++>=5)break;
        direction=rand()%4;
    }
    latch_ai_direction(n,direction);
}

void apply_ai_ground_wander_high_turn_rate(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int direction=decode_ai_direction_mask(n),retries;
    if(!ai_state.enabled[n] || rand()%6==0)direction=rand()%4;
    ai_state.tries[n]=1;
    retries=0;
    for(;;) {
        if(demo_ai_cell_in_bounds(x+step_x[direction],y+step_y[direction])) {
            if(board_age[y+step_y[direction]][x+step_x[direction]]<241)break;
            if(demo_ai_cell_has_no_die_index(x+2*step_x[direction],y+2*step_y[direction]) && demo_ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction]))break;
        }
        if(retries++>=5)break;
        direction=rand()%4;
    }
    apply_ai_direction(n,direction);
}

/* Search at most ten cells across sinking dice and apply the first step toward a zero-occupancy cell. */
void apply_basic_ai_sinking_die_escape(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[10],ys[10],directions[10];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(demo_ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==0) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-1 && board_age[ys[i]][xs[i]]-board_age[y][x]<240) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) {apply_ai_relative_age_wander_step(n);return;}
                }
            }
        }
    }
    apply_ai_relative_age_wander_step(n);
}

/* Search through sinking dice for a rollable die, preserving the first step of each path. Fall back to an age-limited step when the ten-cell search fills or fails. */
void seek_rollable_die_for_advanced_ai(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[10],ys[10],directions[10];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(demo_ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==0) {
                if(i==0)apply_ai_direction(n,j);
                else apply_ai_direction(n,directions[i]);
                return;
            } else if(board_occupancy[y][x]==-1 && board_age[ys[i]][xs[i]]-board_age[y][x]<240) {
                for(k=0;k<count;k++)if(xs[k]==x && ys[k]==y)break;
                if(k==count) {
                    xs[count]=x;ys[count]=y;
                    if(i==0)directions[count]=j;
                    else directions[count]=directions[i];
                    count++;
                    if(count==10) {apply_advanced_ai_age_delta_step(n);return;}
                }
            }
        }
    }
    apply_advanced_ai_age_delta_step(n);
}

/* Find a ground route to a rising die no older than 240 frames, falling back to basic ground movement if the search fails. */
void apply_basic_ai_ground_die_search(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[30],ys[30],directions[30];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(demo_ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==-2 && board_age[y][x]<241) {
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
                    if(count==30) {apply_ai_ground_wander_high_turn_rate(n);return;}
                }
            }
        }
    }
    apply_ai_ground_wander_high_turn_rate(n);
}

/* Find a ground route to a rising die no older than 240 frames, falling back to advanced ground movement if the search fails. */
void apply_advanced_ai_ground_die_search(int n)
{
    int start_x=ai_player_columns[n],start_y=ai_player_rows[n];
    int xs[30],ys[30],directions[30];
    int count=1,i,j,k,x,y;
    xs[0]=start_x;ys[0]=start_y;directions[0]=-1;
    for(i=0;i<count;i++)for(j=0;j<4;j++) {
        x=xs[i]+step_x[j];y=ys[i]+step_y[j];
        if(demo_ai_cell_in_bounds(x,y)) {
            if(board_occupancy[y][x]==-2 && board_age[y][x]<241) {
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
                    if(count==30) {apply_ai_ground_wander_low_turn_rate(n);return;}
                }
            }
        }
    }
    apply_ai_ground_wander_low_turn_rate(n);
}

/* Consider every period-th die and latch the first available pursuit direction toward a young sinking die other than one. */
void pursue_sampled_sinking_die(int n,int period)
{
    int i,direction,x,y;
    for(i=0;i<100;i++) {
        if(ai_die_states[i]==-1 && i%period==0) {
            x=ai_die_columns[i];y=ai_die_rows[i];
            if(board_age[y][x]<241 && board_values[y][x]!=1) {
                direction=pursue(n,ai_die_columns[i],ai_die_rows[i]);
                if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
            }
        }
    }
    latch_ai_cluster_growth_move(n,1,1,1);
}

/* Prefer a roll that brings one to the top without reversing direction. The search flag selects the fallback when no such roll is available. */
void choose_ai_one_face_move(int n,int search)
{
    int x=ai_player_columns[n],y=ai_player_rows[n];
    int value=ai_die_orientation_codes[ai_player_die_indices[n]]/1000;
    int i=0,direction;
    if(value==1) {
        if(rand()&1){latch_basic_ai_wander_direction(n);return;}
        for(;;) {
            direction=rand()%4;
            if(demo_ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction])==1)break;
            i++;
            if(i>=3)break;
        }
        if(i==4){latch_basic_ai_wander_direction(n);return;}
        latch_ai_direction(n,direction);
        return;
    }
    for(i=0;i<4;i++) {
        if(ai_die_top_after_roll(ai_player_die_indices[n],i)==1 && demo_ai_cell_has_no_die_index(x+step_x[i],y+step_y[i]) && i!=opposite_ai_direction(decode_ai_direction_mask(n))) {
            latch_ai_direction(n,i);return;
        }
    }
    if(!search)latch_basic_ai_wander_direction(n);
    else latch_ai_cluster_growth_move(n,1,2,1);
}

/* Try to approach a larger incomplete cluster from an isolated die, or choose an alternate move when already grouped. */
void choose_ai_partial_cluster_direction(int n)
{
    int x=ai_player_columns[n],y=ai_player_rows[n],neighbor_value;
    int value=ai_die_orientation_codes[ai_player_die_indices[n]]/1000;
    int best=count_ai_value_cluster(x,y,value),direction=AI_DIR_UNSET,i,nx,ny,count;
    if(best==1) {
        for(i=0;i<4;i++) {
            nx=x+step_x[i];ny=y+step_y[i];
            /* Original compares this uninitialised local before the next count. */
            if(demo_ai_cell_allows_roll_search(nx,ny) && neighbor_value>=3 && board_occupancy[ny][nx]!=0) {
                count=count_ai_value_cluster(nx,ny,neighbor_value);
                if(best<count && count<neighbor_value) {best=count;direction=i;}
            }
        }
        if(direction<AI_DIR_UP || opposite_ai_direction(decode_ai_direction_mask(n))==direction)goto fallback;
    } else {
        if(rand()&1)goto fallback;
        for(i=0;i<3;i++) {
            direction=rand()%4;
            if(demo_ai_cell_has_rollable_die(x+step_x[direction],y+step_y[direction])==1)break;
        }
        if(i==3)goto fallback;
    }
    latch_ai_direction(n,direction);return;
fallback:
    latch_basic_ai_wander_direction(n);
}

/* Rotate pursuit among active ground players, tracking encounters across calls. Use partial-cluster movement when no pursuit direction is available. */
void pursue_ground_player_or_seek_cluster(int n)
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
        if(find_player_with_max_active_value()==other)visited[other]=0;
        if(visited[other]==0 && ai_player_die_indices[other]<0 && players[other].active>0) {
            direction=pursue(n,ai_player_columns[other],ai_player_rows[other]);
            if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
        }
    }
    choose_ai_partial_cluster_direction(n);
}
/* Rotate pursuit among active ground players with mode-dependent visit tracking, then try the one-face strategy if pursuit fails. */
void pursue_ground_player_or_seek_one(int n,int avoid_smallest)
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
            if(!avoid_smallest && find_player_with_min_active_value()==other)visited[other]=1;
        }
        if(visited[other]==0 && ai_player_die_indices[other]<0 && players[other].active>0) {
            direction=pursue(n,ai_player_columns[other],ai_player_rows[other]);
            if(direction!=AI_DIR_NONE) {latch_ai_direction(n,direction);return;}
        }
    }
    choose_ai_one_face_move(n,avoid_smallest);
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
void latch_ai_direction(int n,int direction)
{
    ai_state.latched[n]=direction;
    players[n].history[0]=ai_state.direction[n];
}

void refresh_ai_board(void)
{
    int x,y,i,j,state,value;
    for(x=0;x<player_config->width;x++)for(y=0;y<player_config->width;y++) {
        board_values[y][x]=board_occupancy[y][x]=0;
        board_age[y][x]=0;
        board_occupancy[y][x]=-5;
        ai_cell_die_indices[y][x]=-1;
    }
    for(i=0;i<100;i++) {
        state=demo_dice_pool[i].state;
        if(state>0) {
            x=demo_dice_pool[i].column+step_x[state-1];
            y=demo_dice_pool[i].row+step_y[state-1];
            value=roll_resource_die(demo_dice_pool[i].orientation_code,state);
            ai_cell_orientation_codes[y][x]=value;
            board_values[y][x]=value/1000;
            board_occupancy[y][x]=state;
            ai_cell_die_indices[y][x]=i;
            board_age[y][x]=480;
        } else {
            x=demo_dice_pool[i].column;y=demo_dice_pool[i].row;
            value=demo_dice_pool[i].orientation_code;
            if(state>=-2) {
                ai_cell_orientation_codes[y][x]=value;
                board_values[y][x]=value/1000;
                board_occupancy[y][x]=state;
                ai_cell_die_indices[y][x]=i;
                board_age[y][x]=demo_dice_pool[i].timer;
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

/* Decode direction masks 0x1000, 0x2000, 0x4000 and 0x8000 as step indices 0 (+Y), 1 (+X), 2 (-Y) and 3 (-X). Other masks select 4 (no movement). */
static __inline__ int direction_key(int n)
{
    switch(ai_state.direction[n]) {
    case 0x1000: return 0;
    case 0x2000: return 1;
    case 0x4000: return 2;
    case 0x8000: return 3;
    default: return 4;
    }
}
/* Reverse a board step: 0 (+Y) pairs with 2 (-Y), and 1 (+X) with 3 (-X). Other inputs yield 4 (no step). */
static __inline__ int opposite_direction(int direction)
{
    switch(direction) {
    case AI_DIR_UP:return 2;
    case AI_DIR_RIGHT:return 3;
    case AI_DIR_DOWN:return 0;
    case AI_DIR_LEFT:return 1;
    default:return 4;
    }
}
static __inline__ int on_board(int x, int y)
{
    if (x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth)
        return 0;
    return 1;
}
/* One AI step for player n: every fifth frame refreshes one kind of decision
   (the frame slot picks which), then the last slot acts on them. */
void update_advanced_ai(int n, int mode)
{
    static int search_depth = 1;
    int x, y;
    if (ai_state.timer[n] > 0) ai_state.timer[n]++;
    if (ai_player_die_indices[n] < 0) {
        if (ai_state.timer[n] >= 10) {
            apply_ai_direction(n, ai_state.latched[n]);
            ai_state.timer[n] = 0; ai_state.enabled[n] = ai_state.tries[n]; ai_state.tries[n] = 0;
        }
    } else {
        if (ai_state.timer[n] >= 10 && demo_dice_pool[ai_player_die_indices[n]].state == DIE_STATE_STANDING) {
            apply_ai_direction(n, ai_state.latched[n]);
            ai_state.timer[n] = 0; ai_state.enabled[n] = ai_state.tries[n]; ai_state.tries[n] = 0;
        }
    }
    if (ginfo.frame % 5 == 1) {
        ai_decisions[3] = -1;
        if (mode >= 14) seek_one_roll(n);
        search_depth = 1;
        if (mode == 15 || mode == 16) search_depth = 2;
        if (mode == 17 || mode == 18) search_depth = 3;
    } else if (ginfo.frame % 5 == 2) {
        ai_decisions[5] = -1;
        if (mode == 13) pursue_active_player(n, 0);
        if (mode == 16) pursue_active_player(n, 0);
        if (mode == 17) pursue_active_player(n, 0);
        if (mode == 18) pursue_active_player(n, 1);
        search_ai_rolls(n, 0, search_depth);
    } else if (ginfo.frame % 5 == 3) {
        search_ai_rolls(n, 1, search_depth);
    } else if (ginfo.frame % 5 == 4) {
        ai_decisions[2] = -1;
        if (mode == 18) demo_seek_cluster_completion(n);
    } else {
        if (ai_player_die_indices[n] < 0) {
            ai_state.enabled[n] = ai_state.tries[n]; ai_state.tries[n] = 0;
            apply_advanced_ai_ground_die_search(n); return;
        }
        if (ai_die_states[ai_player_die_indices[n]] == -1) {
            ai_state.enabled[n] = ai_state.tries[n]; ai_state.tries[n] = 0;
            seek_rollable_die_for_advanced_ai(n); return;
        }
        if (ai_player_columns[n] != ai_state.negative[0][n] || ai_player_rows[n] != ai_state.negative[1][n]) {
            ai_state.negative[0][n] = ai_player_columns[n]; ai_state.negative[1][n] = ai_player_rows[n]; ai_state.timer[n] = 1;
        }
        select_ai_direction(n);
        x = ai_player_columns[n] + step_x[direction_key(n)];
        y = ai_player_rows[n] + step_y[direction_key(n)];
        if (!on_board(x, y) && ai_state.timer[n] == 0) apply_ai_direction(n, rand() % 4);
        else if (board_occupancy[y][x] == -1 && board_age[y][x] >= 241 && ai_state.timer[n] == 0) apply_ai_direction(n, rand() % 4);
    }
    players[n].history[0] = ai_state.direction[n];
}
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
        if(ai_decisions[6]!=-1 && ai_decisions[6]!=opposite_direction(direction_key(n))) {
            latch_ai_direction(n,ai_decisions[6]);return;
        }
    } else {
        if(ai_decisions[7]!=-1 && ai_decisions[7]!=opposite_direction(direction_key(n))) {
            latch_ai_direction(n,ai_decisions[7]);return;
        }
    }
    latch_advanced_ai_wander_direction(n);
}

static __inline__ int board_cell_ready(int x, int y)
{
    if (x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth)
        return 0;
    if (ai_cell_die_indices[y][x] < 0)
        return 1;
    if (board_occupancy[y][x] == -1 && board_age[y][x] >= 241)
        return 0;
    return 1;
}
static __inline__ int empty_cell(int x, int y)
{
    if (x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth)
        return 0;
    return board_occupancy[y][x] == 0;
}
static __inline__ int ai_can_seek_missing_value(int n, int value)
{
    int i;
    if (value == 1)
        return 0;
    for (i = 1; i < 7; i++) {
        if (players[n].mode_counters[i] == value)
            return 0;
        if (players[n].mode_counters[i] == -value)
            return 0;
    }
    return 1;
}
/* Search one pair of initial directions up to three rolls deep. Record a cluster completion or, failing that, the first move toward a larger cluster. */
void search_ai_rolls(int n, int axis, int depth)
{
    int best_direction, best_count, x, y, nx, ny, px, py, qx, qy, best_depth, best_value, code;
    int i, j, k, value, count;
    best_depth = 0;
    best_value = 0;
    ai_decisions[axis] = ai_decisions[axis + 6] = -1;
    ai_candidate_face_values[axis] = ai_candidate_face_values[axis + 6] = 0;
    ai_scores[axis] = ai_scores[axis + 6] = 15;
    if (ai_player_die_indices[n] < 0)
        return;
    code = ai_die_orientation_codes[ai_player_die_indices[n]];
    x = ai_player_columns[n];
    y = ai_player_rows[n];
    value = code / 1000;
    best_count = count_ai_value_cluster(x, y, value);
    if (value == 1)
        best_count = 1;
    best_direction = -1;
    for (i = axis * 2; i < axis * 2 + 2; i++) {
        nx = x + step_x[i];
        ny = y + step_y[i];
        if (board_cell_ready(nx, ny)) {
            value = roll_resource_die(code, i + 1) / 1000;
            if (ai_can_seek_missing_value(n, value) && board_occupancy[ny][nx] != 0) {
                count = count_ai_value_cluster(nx, ny, value);
                if (count >= value) {
                    ai_decisions[axis] = i;
                    ai_scores[axis] = 1;
                    ai_candidate_face_values[axis] = value;
                    return;
                }
                if (count > best_count) {
                    best_count = count;
                    best_direction = i;
                    best_depth = 1;
                    best_value = value;
                }
            }
            if (depth >= 2) {
                for (j = 0; j < 4; j++) {
                    px = nx + step_x[j];
                    py = ny + step_y[j];
                    if (board_cell_ready(px, py) && j != opposite_direction(i)) {
                        if (empty_cell(nx, ny))
                            value = ai_die_top_after_roll(ai_cell_die_indices[ny][nx], j);
                        else
                            value = roll_resource_die(roll_resource_die(code, i + 1), j + 1) / 1000;
                        if (ai_can_seek_missing_value(n, value) && board_occupancy[py][px] != 0) {
                            count = count_ai_value_cluster(px, py, value);
                            if (count >= value) {
                                ai_decisions[axis] = i;
                                ai_scores[axis] = 2;
                                ai_candidate_face_values[axis] = value;
                            } else if (count > best_count) {
                                best_count = count;
                                best_direction = i;
                                best_depth = 2;
                                best_value = value;
                            }
                        }
                        if (depth == 3) {
                            for (k = 0; k < 4; k++) {
                                qx = px + step_x[k];
                                qy = py + step_y[k];
                                if (board_cell_ready(qx, qy) && k != opposite_direction(j)) {
                                    if (empty_cell(px, py))
                                        value = ai_die_top_after_roll(ai_cell_die_indices[py][px], k);
                                    else if (empty_cell(nx, ny))
                                        value = roll_resource_die(roll_resource_die(ai_cell_orientation_codes[ny][nx], i + 1), j + 1) / 1000;
                                    else
                                        value = roll_resource_die(roll_resource_die(roll_resource_die(code, i + 1), j + 1), k + 1) / 1000;
                                    if (ai_can_seek_missing_value(n, value) && board_occupancy[qy][qx] != 0) {
                                        count = count_ai_value_cluster(qx, qy, value);
                                        if (count >= value && ai_scores[axis] > 3) {
                                            ai_decisions[axis] = i;
                                            ai_scores[axis] = 3;
                                            ai_candidate_face_values[axis] = value;
                                        } else if (count > best_count) {
                                            best_count = count;
                                            best_direction = i;
                                            best_depth = 3;
                                            best_value = value;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (ai_decisions[axis] == -1) {
        ai_decisions[axis + 6] = best_direction;
        ai_scores[axis + 6] = best_depth;
        ai_candidate_face_values[axis + 6] = best_value;
    }
}

static __inline__ int has_value(int n, int value)
{
    int i;
    for (i = 1; i < 7; i++) {
        if (players[n].mode_counters[i] == value)
            return 1;
        if (players[n].mode_counters[i] == -value)
            return 1;
    }
    return 0;
}
static __inline__ int cell_has_negative_motion_index(int x, int y)
{
    if (x < 0 || x >= player_config->width || y < 0 || y >= player_config->depth)
        return 0;
    return ai_cell_die_indices[y][x] < 0;
}
/* Seeks a cluster one die short of clearing and steers player n to the free
   cell from which a die can be rolled in to complete it; kept int with bare
   returns because a void return changes branch register allocation. */
int demo_seek_cluster_completion(int n)
{
    int i, j, k, x, y, nx, ny, value, count;
    ai_decisions[2] = -1;
    ai_scores[2] = 0;
    for (i = 0; i < 100; i++) {
        if (ai_die_states[i] != -1)
            continue;
        x = ai_die_columns[i];
        y = ai_die_rows[i];
        value = board_values[y][x];
        count = 1;
        if (value != 1 || !has_value(n, value))
            count = count_ai_value_cluster(x, y, value);
        if (count == 1 || count < value - 1)
            continue;
        for (j = 0; j < 4; j++) {
            if (cell_has_negative_motion_index(x + step_x[j], y + step_y[j])) {
                for (k = 0; k < 4; k++) {
                    nx = x + step_x[j] + step_x[k];
                    ny = y + step_y[j] + step_y[k];
                    if (empty_cell(nx, ny) && ai_die_top_after_roll(ai_cell_die_indices[ny][nx], opposite_direction(k)) == value) {
                        if (ai_player_columns[n] != nx || ai_player_rows[n] != ny) {
                            ai_decisions[2] = choose_ai_roll_setup_step(n, nx, ny, k);
                            ai_scores[2] = value;
                            return;
                        }
                    }
                }
            }
        }
    }
}

/* Choose a step toward the pursuit target, returning 4 when the player already occupies its cell. */
static __inline__ int pursue_target(int n,int x,int y)
{
    if(rand()&1) {
        if(y<ai_player_rows[n])return 2;
        if(y>ai_player_rows[n])return 0;
    }
    if(x<ai_player_columns[n])return 3;
    if(x>ai_player_columns[n])return 1;
    if(y<ai_player_rows[n])return 2;
    if(y>ai_player_rows[n])return 0;
    return 4;
}
int pursue_active_player(int n,int set)
{
    static int reached=0;
    if(ai_player_die_indices[active_player]>=0)reached=0;
    if(ai_player_columns[n]==ai_player_columns[active_player] && ai_player_rows[n]==ai_player_rows[active_player])reached=1-set;
    else if(reached==0 && ai_player_die_indices[active_player]<0 && players[active_player].mode_counters[1])
        ai_decisions[5]=pursue_target(n,ai_player_columns[active_player],ai_player_rows[active_player]);
}

/* Reverse the approach direction for a roll onto one: 0 (+Y) exchanges with 2 (-Y), and 1 (+X) with 3 (-X). Return 4 for no step. */
static __inline__ int opposite(int direction)
{
    switch(direction) {
    case AI_DIR_UP:return 2;
    case AI_DIR_RIGHT:return 3;
    case AI_DIR_DOWN:return 0;
    case AI_DIR_LEFT:return 1;
    default:return 4;
    }
}
int seek_one_roll(int n)
{
    int count=0,i,j,k,x,y,nx,ny;
    ai_decisions[3]=-1;ai_scores[3]=0;
    if(has_value(n,1))return;
    for(i=0;i<100;i++)if(ai_die_orientation_codes[i]/1000==1 && ai_die_states[i]==0)count++;
    if(count==0)return;
    for(i=0;i<100;i++) {
        if(ai_die_states[i]==-1) {
            x=ai_die_columns[i];y=ai_die_rows[i];
            for(j=0;j<4;j++) {
                if(cell_has_negative_motion_index(x+step_x[j],y+step_y[j])) {
                    for(k=0;k<4;k++) {
                        nx=x+step_x[j]+step_x[k];ny=y+step_y[j]+step_y[k];
                        if(empty_cell(nx,ny) && ai_die_top_after_roll(ai_cell_die_indices[ny][nx],opposite(k))==1) {
                            if(ai_player_columns[n]!=nx || ai_player_rows[n]!=ny)ai_decisions[3]=choose_ai_roll_setup_step(n,nx,ny,k);
                            else ai_decisions[3]=opposite(k);
                            return;
                        }
                    }
                }
            }
        }
    }
}

/* Map 0 (+Y), 1 (+X), 2 (-Y), and 3 (-X) to pad masks 0x1000, 0x2000, 0x4000, and 0x8000 respectively. Clear both direction fields for other inputs. */
static __inline__ void set_direction(int n,int direction)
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
static __inline__ void latch_direction(int n,int direction)
{
    ai_state.latched[n]=direction;
    players[n].history[0]=ai_state.direction[n];
}
/* One AI step for player n in the scripted modes; harder modes hand over to
   update_advanced_ai. */
int update_player_ai(int n,int mode)
{
    int x,y;
    if(mode>=11) {update_advanced_ai(n,mode);return;}
    if(players[n].active<=0)return;
    if(ai_state.timer[n]>0)ai_state.timer[n]++;
    if(ai_player_die_indices[n]<0) {
        if(ai_state.timer[n]>=3) {
            set_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    } else {
        if(ai_state.timer[n]>=3 && demo_dice_pool[ai_player_die_indices[n]].state==DIE_STATE_STANDING) {
            set_direction(n,ai_state.latched[n]);
            ai_state.timer[n]=0;ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        }
    }
    if(ginfo.frame%5==n) {
        if(ai_player_die_indices[n]<0) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            apply_basic_ai_ground_die_search(n);return;
        }
        if(ai_die_states[ai_player_die_indices[n]]==-1) {
            ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
            apply_basic_ai_sinking_die_escape(n);return;
        }
        if(ai_player_columns[n]!=ai_state.negative[0][n] || ai_player_rows[n]!=ai_state.negative[1][n]) {
            ai_state.negative[6][n]=ai_state.negative[4][n];ai_state.negative[7][n]=ai_state.negative[5][n];
            ai_state.negative[4][n]=ai_state.negative[2][n];ai_state.negative[5][n]=ai_state.negative[3][n];
            ai_state.negative[2][n]=ai_state.negative[0][n];ai_state.negative[3][n]=ai_state.negative[1][n];
            ai_state.negative[0][n]=ai_player_columns[n];ai_state.negative[1][n]=ai_player_rows[n];ai_state.timer[n]=1;
        }
        if(mode==1)latch_ai_cluster_growth_move(n,3,2,2);
        if(mode==2)pursue_sampled_sinking_die(n,10);
        if(mode==3)latch_ai_cluster_growth_move(n,2,2,2);
        if(mode==4)pursue_ground_player_or_seek_one(n,0);
        if(mode==5)pursue_ground_player_or_seek_cluster(n);
        if(mode==6)latch_ai_cluster_growth_move(n,3,2,2);
        if(mode==7)pursue_sampled_sinking_die(n,1);
        if(mode==8)latch_ai_cluster_growth_move(n,2,2,2);
        if(mode==9)pursue_ground_player_or_seek_one(n,1);
        if(mode==10)pursue_ground_player_or_seek_cluster(n);
        x=ai_player_columns[n]+step_x[direction_key(n)];
        y=ai_player_rows[n]+step_y[direction_key(n)];
        if(!on_board(x,y) && ai_state.timer[n]==0)set_direction(n,rand()%4);
        else if(board_occupancy[y][x]==-1 && board_age[y][x]>=241 && ai_state.timer[n]==0)set_direction(n,rand()%4);
        if(ai_state.negative[6][n]==ai_state.negative[2][n] && ai_state.negative[7][n]==ai_state.negative[3][n]
            && ai_state.negative[4][n]==ai_state.negative[0][n] && ai_state.negative[5][n]==ai_state.negative[1][n]
            && ai_state.negative[6][n]==ai_player_columns[n] && ai_state.negative[7][n]==ai_player_rows[n])latch_direction(n,rand()%4);
    }
    players[n].history[0]=ai_state.direction[n];
}

void run_ai_strategy(int n,int mode)
{
    if(players[n].active<=0)return;
    if(ai_player_die_indices[n]<0) {
        ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        apply_basic_ai_ground_die_search(n);return;
    }
    if(ai_die_states[ai_player_die_indices[n]]==-1) {
        ai_state.enabled[n]=ai_state.tries[n];ai_state.tries[n]=0;
        apply_basic_ai_sinking_die_escape(n);return;
    }
    if(mode==1)latch_ai_cluster_growth_move(n,3,2,2);
    if(mode==2)pursue_sampled_sinking_die(n,10);
    if(mode==3)latch_ai_cluster_growth_move(n,2,2,2);
    if(mode==4)pursue_ground_player_or_seek_one(n,0);
    if(mode==5)pursue_ground_player_or_seek_cluster(n);
    if(mode==6)latch_ai_cluster_growth_move(n,3,2,2);
    if(mode==7)pursue_sampled_sinking_die(n,1);
    if(mode==8)latch_ai_cluster_growth_move(n,2,2,2);
    if(mode==9)pursue_ground_player_or_seek_one(n,1);
    if(mode==10)pursue_ground_player_or_seek_cluster(n);
}
