/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
//

/*****************************************************************************
 * name:		ai_main.h
 *
 * desc:		Quake3 bot AI
 *
 * $Archive: /source/code/botai/ai_chat.c $
 *
 *****************************************************************************/

//#define DEBUG
#define CTF

#define MAX_ITEMS					256
//bot flags
#define BFL_STRAFERIGHT				1	//strafe to the right
#define BFL_ATTACKED				2	//bot has attacked last ai frame
#define BFL_ATTACKJUMPED			4	//bot jumped during attack last frame
#define BFL_AIMATENEMY				8	//bot aimed at the enemy this frame
#define BFL_AVOIDRIGHT				16	//avoid obstacles by going to the right
#define BFL_IDEALVIEWSET			32	//bot has ideal view angles set
#define BFL_FIGHTSUICIDAL			64	//bot is in a suicidal fight
#define BFL_TACTICS_SURVIVAL_FLEE		128	//ai_bot_tactics: gauntlet flee, skip aim-at-enemy
//long term goal types
#define LTG_TEAMHELP				1	//help a team mate
#define LTG_TEAMACCOMPANY			2	//accompany a team mate
#define LTG_DEFENDKEYAREA			3	//defend a key area
#define LTG_GETFLAG					4	//get the enemy flag
#define LTG_RUSHBASE				5	//rush to the base
#define LTG_RETURNFLAG				6	//return the flag
#define LTG_CAMP					7	//camp somewhere
#define LTG_CAMPORDER				8	//ordered to camp somewhere
#define LTG_PATROL					9	//patrol
#define LTG_GETITEM					10	//get an item
#define LTG_KILL					11	//kill someone
#define LTG_HARVEST					12	//harvest skulls
#define LTG_ATTACKENEMYBASE			13	//attack the enemy base
#define LTG_MAKELOVE_UNDER			14
#define LTG_MAKELOVE_ONTOP			15
//Long term DD goals
#define LTG_POINTA				16	//Take/Defend point A
#define LTG_POINTB				17	//Take/Defend point B
//Long term DD goals
#define LTG_DOMROAM                             18      //Go for a non taken point.
#define LTG_DOMHOLD                             19      //Pick a point and hold it.
//some goal dedication times
#define TEAM_HELP_TIME				60	//1 minute teamplay help time
#define TEAM_ACCOMPANY_TIME			600	//10 minutes teamplay accompany time
#define TEAM_DEFENDKEYAREA_TIME		600	//10 minutes ctf defend base time
#define TEAM_CAMP_TIME				600	//10 minutes camping time
#define TEAM_PATROL_TIME			600	//10 minutes patrolling time
#define TEAM_LEAD_TIME				600	//10 minutes taking the lead
#define TEAM_GETITEM_TIME			60	//1 minute
#define	TEAM_KILL_SOMEONE			180	//3 minute to kill someone
#define TEAM_ATTACKENEMYBASE_TIME	600	//10 minutes
#define TEAM_HARVEST_TIME			120	//2 minutes
#define CTF_GETFLAG_TIME			600	//10 minutes ctf get flag time
#define CTF_RUSHBASE_TIME			120	//2 minutes ctf rush base time
#define CTF_RETURNFLAG_TIME			180	//3 minutes to return the flag
#define CTF_ROAM_TIME				60	//1 minute ctf roam time
//Time for Double Domination tasks
#define DD_POINTA				600
#define DD_POINTB				600
//patrol flags
#define PATROL_LOOP					1
#define PATROL_REVERSE				2
#define PATROL_BACK					4
//teamplay task preference
#define TEAMTP_DEFENDER				1
#define TEAMTP_ATTACKER				2
//CTF strategy
#define CTFS_AGRESSIVE				1
//copied from the aas file header
#define PRESENCE_NONE				1
#define PRESENCE_NORMAL				2
#define PRESENCE_CROUCH				4
//
#define MAX_PROXMINES				64

//check points
typedef struct bot_waypoint_s
{
	int			inuse;
	char		name[32];
	bot_goal_t	goal;
	struct		bot_waypoint_s *next, *prev;
} bot_waypoint_t;

#define MAX_ACTIVATESTACK		8
#define MAX_ACTIVATEAREAS		32

typedef struct bot_activategoal_s
{
	int inuse;
	bot_goal_t goal;						//goal to activate (buttons etc.)
	float time;								//time to activate something
	float start_time;						//time starting to activate something
	float justused_time;					//time the goal was used
	int shoot;								//true if bot has to shoot to activate
	int weapon;								//weapon to be used for activation
	vec3_t target;							//target to shoot at to activate something
	vec3_t origin;							//origin of the blocking entity to activate
	int areas[MAX_ACTIVATEAREAS];			//routing areas disabled by blocking entity
	int numareas;							//number of disabled routing areas
	int areasdisabled;						//true if the areas are disabled for the routing
	struct bot_activategoal_s *next;		//next activate goal on stack
} bot_activategoal_t;

#include "ai_bot_combat.h"
#include "ai_bot_item_timing.h"
#include "ai_bot_opponent.h"
#include "ai_bot_nav_guard.h"
#include "ai_bot_elim_seek.h"

//bot state
typedef struct bot_state_s
{
	int inuse;										//true if this state is used by a bot client
	int botthink_residual;							//residual for the bot thinks
	int client;										//client number of the bot
	int entitynum;									//entity number of the bot
	playerState_t cur_ps;							//current player state
	int last_eFlags;								//last ps flags
	usercmd_t lastucmd;								//usercmd from last frame
	int entityeventTime[1024];						//last entity event time
	//
	bot_settings_t settings;						//several bot settings
	int (*ainode)(struct bot_state_s *bs);			//current AI node
	float thinktime;								//time the bot thinks this frame
	vec3_t origin;									//origin of the bot
	vec3_t velocity;								//velocity of the bot
	int presencetype;								//presence type of the bot
	vec3_t eye;										//eye coordinates of the bot
	int areanum;									//the number of the area the bot is in
	int inventory[MAX_ITEMS];						//string with items amounts the bot has
	int tfl;										//the travel flags the bot uses
	int flags;										//several flags
	int respawn_wait;								//wait until respawned
	int lasthealth;									//health value previous frame
	int lastkilledplayer;							//last killed player
	int lastkilledby;								//player that last killed this bot
	int botdeathtype;								//the death type of the bot
	int enemydeathtype;								//the death type of the enemy
	int botsuicide;									//true when the bot suicides
	int enemysuicide;								//true when the enemy of the bot suicides
	int setupcount;									//true when the bot has just been setup
	int map_restart;									//true when the map is being restarted
	int entergamechat;								//true when the bot used an enter game chat
	int num_deaths;									//number of time this bot died
	int num_kills;									//number of kills of this bot
	int revenge_enemy;								//the revenge enemy
	int revenge_kills;								//number of kills the enemy made
	int lastframe_health;							//health value the last frame
	int lasthitcount;								//number of hits last frame
	int chatto;										//chat to all or team
	float walker;									//walker charactertic
	float ltime;									//local bot time
	float entergame_time;							//time the bot entered the game
	float ltg_time;									//long term goal time
	float nbg_time;									//nearby goal time
	float respawn_time;								//time the bot takes to respawn
	float respawnchat_time;							//time the bot started a chat during respawn
	float chase_time;								//time the bot will chase the enemy
	float enemyvisible_time;						//time the enemy was last visible
	float check_time;								//time to check for nearby items
	float stand_time;								//time the bot is standing still
	float lastchat_time;							//time the bot last selected a chat
	float kamikaze_time;							//time to check for kamikaze usage
	float invulnerability_time;						//time to check for invulnerability usage
	float standfindenemy_time;						//time to find enemy while standing
	float attackstrafe_time;						//time the bot is strafing in one dir
	float attackcrouch_time;						//time the bot will stop crouching
	float attackchase_time;							//time the bot chases during actual attack
	float attackjump_time;							//time the bot jumped during attack
	float enemysight_time;							//time before reacting to enemy
	float enemydeath_time;							//time the enemy died
	float enemyposition_time;						//time the position and velocity of the enemy were stored
	float defendaway_time;							//time away while defending
	float defendaway_range;							//max travel time away from defend area
	float rushbaseaway_time;						//time away from rushing to the base
	float attackaway_time;							//time away from attacking the enemy base
	float harvestaway_time;							//time away from harvesting
	float ctfroam_time;								//time the bot is roaming in ctf
	float killedenemy_time;							//time the bot killed the enemy
	float arrive_time;								//time arrived (at companion)
	float lastair_time;								//last time the bot had air
	float jumppad_avoid_until;						/* do not path via jumppads until this time */
	int jumppad_last_ent;							/* last trigger_push entity touched */
	float teleport_time;							//last time the bot teleported
	float camp_time;								//last time camped
	float camp_range;								//camp range
	float weaponchange_time;						//time the bot started changing weapons
	float firethrottlewait_time;					//amount of time to wait
	float firethrottleshoot_time;					//amount of time to shoot
	float notblocked_time;							//last time the bot was not blocked
	float blockedbyavoidspot_time;					//time blocked by an avoid spot
	float predictobstacles_time;					//last time the bot predicted obstacles
	int predictobstacles_goalareanum;				//last goal areanum the bot predicted obstacles for
	vec3_t aimtarget;
	vec3_t enemyvelocity;							//enemy velocity 0.5 secs ago during battle
	vec3_t enemyorigin;								//enemy origin 0.5 secs ago during battle
	//
	int kamikazebody;								//kamikaze body
	int proxmines[MAX_PROXMINES];
	int numproxmines;
	//
	int character;									//the bot character
	int ms;											//move state of the bot
	int gs;											//goal state of the bot
	int cs;											//chat state of the bot
	int ws;											//weapon state of the bot
	//
	int enemy;										//enemy entity number
	int lastenemyareanum;							//last reachability area the enemy was in
	vec3_t lastenemyorigin;							//last origin of the enemy in the reachability area
	int weaponnum;									//current weapon number
	vec3_t viewangles;								//current view angles
	vec3_t ideal_viewangles;						//ideal view angles
	vec3_t viewanglespeed;
	//
	int ltgtype;									//long term goal type
	// team goals
	int teammate;									//team mate involved in this team goal
	int decisionmaker;								//player who decided to go for this goal
	int ordered;									//true if ordered to do something
	float order_time;								//time ordered to do something
	int owndecision_time;							//time the bot made it's own decision
	bot_goal_t teamgoal;							//the team goal
	bot_goal_t altroutegoal;						//alternative route goal
	float reachedaltroutegoal_time;					//time the bot reached the alt route goal
	float teammessage_time;							//time to message team mates what the bot is doing
	float teamgoal_time;							//time to stop helping team mate
	float teammatevisible_time;						//last time the team mate was NOT visible
	int teamtaskpreference;							//team task preference
	// last ordered team goal
	int lastgoal_decisionmaker;
	int lastgoal_ltgtype;
	int lastgoal_teammate;
	bot_goal_t lastgoal_teamgoal;
	// for leading team mates
	int lead_teammate;								//team mate the bot is leading
	bot_goal_t lead_teamgoal;						//team goal while leading
	float lead_time;								//time leading someone
	float leadvisible_time;							//last time the team mate was visible
	float leadmessage_time;							//last time a messaged was sent to the team mate
	float leadbackup_time;							//time backing up towards team mate
	//
	char teamleader[32];							//netname of the team leader
	float askteamleader_time;						//time asked for team leader
	float becometeamleader_time;					//time the bot will become the team leader
	float teamgiveorders_time;						//time to give team orders
	float lastflagcapture_time;						//last time a flag was captured
	int numteammates;								//number of team mates
	int redflagstatus;								//0 = at base, 1 = not at base
	int blueflagstatus;								//0 = at base, 1 = not at base
	int neutralflagstatus;							//0 = at base, 1 = our team has flag, 2 = enemy team has flag, 3 = enemy team dropped the flag
	int flagstatuschanged;							//flag status changed
	int forceorders;								//true if forced to give orders
	int flagcarrier;								//team mate carrying the enemy flag
	int ctfstrategy;								//ctf strategy
	char subteam[32];								//sub team name
	float formation_dist;							//formation team mate intervening space
	char formation_teammate[16];					//netname of the team mate the bot uses for relative positioning
	float formation_angle;							//angle relative to the formation team mate
	vec3_t formation_dir;							//the direction the formation is moving in
	vec3_t formation_origin;						//origin the bot uses for relative positioning
	bot_goal_t formation_goal;						//formation goal

	bot_activategoal_t *activatestack;				//first activate goal on the stack
	bot_activategoal_t activategoalheap[MAX_ACTIVATESTACK];	//activate goal heap

	bot_waypoint_t *checkpoints;					//check points
	bot_waypoint_t *patrolpoints;					//patrol points
	bot_waypoint_t *curpatrolpoint;					//current patrol point the bot is going for
	int patrolflags;								//patrol flags

	/* ---- BOT ENHANCED (foundation): ai_bot_combat.c, ai_bot_events.c ---- */
	bot_combat_intent_t	combat;
	int			evt_pending;
	int			evt_attacker;
	int			evt_damage;
	int			evt_mod;
	float		enh_goal_last_push_time;
	int		enh_cached_active;
	int		enh_cached_debug;
	int		enh_travel_tfl;
	qboolean	enh_travel_tfl_valid;
	/* ---- end BOT ENHANCED ---- */

	/* ---- BOT ITEMS: ai_bot_items.c — remove this block to revert ---- */
	qboolean	item_commit_active;
	qboolean	item_commit_timing;		/* pre-spawn / timing pursuit commit */
	qboolean	item_commit_detour;		/* brief snag while primary suspended */
	qboolean	item_commit_opportune;	/* health/armor snag while primary suspended */
	qboolean	item_commit_suspended;	/* primary timing commit saved */
	int			item_commit_kind;		/* BOT_ITEM_* while committed */
	float		item_commit_until;
	float		item_next_scan_time;
	float		item_opportune_next_scan_time;
	float		item_opportune_block_until;
	bot_goal_t	item_commit_goal;
	bot_goal_t	item_commit_suspended_goal;
	int			item_commit_suspended_kind;
	float		item_commit_suspended_until;
	qboolean	item_commit_suspended_timing;
	float		item_commit_suspended_progress_time;
	vec3_t		item_commit_suspended_progress_origin;
	int			item_commit_snap_health;
	int			item_commit_snap_armor;
	int			item_commit_snap_quad;
	int			item_commit_snap_redflag;
	int			item_commit_snap_blueflag;
	int			item_commit_snap_weapon;
	float		item_commit_progress_time;
	vec3_t		item_commit_progress_origin;
	int			item_lj_attempts;
	float		item_lj_lip_since;
	float		item_lj_jump_until;
	int			item_stuck_avoid_num[2];    /* goal numbers to skip after a stuck abort */
	float		item_stuck_avoid_until[2];  /* per-slot avoid expiry times */
	vec3_t		item_filler_avoid_origin; /* cluster ban center for 5/25h loops */
	float		item_filler_avoid_until;
	float		item_arm_life_start;	/* FloatTime at last spawn — weapon arming clock */
	/* ---- end BOT ITEMS ---- */

	/* ---- BOT ITEM TIMING: ai_bot_item_timing.c — remove this block to revert ---- */
	timing_belief_t	timing_track[BOT_TIMING_TRACK_COUNT];
	int				timing_pursue_track;	/* latched slot 0..2, else -1 */
	int				timing_detour_track;	/* opportunistic snag slot, else -1 */
	float			timing_next_plan_time;	/* next random track evaluation */
	float			timing_next_detour_time;/* next on-route detour scan */
	float			timing_detour_block_until; /* global detour cooldown */
	float			timing_spawn_due_at;	/* expected spawn while pursuing (0 = none) */
	float			timing_far_pursue_since;	/* 0 = at pad; else far-pursue stall clock */
	float			timing_next_preempt_time; /* next higher-item preempt scan */
	float			timing_preempt_block_until; /* global preempt cooldown */
	/* ---- end BOT ITEM TIMING ---- */

	/* ---- BOT AIM HARNESS (v1): ai_aim_harness.c — remove this block to revert ---- */
	vec3_t		aimh_goal;
	float		aimh_vel[2];
	float		aimh_motor_inaccuracy;
	qboolean	aimh_combat_aim;
	float		aimh_last_enemy_z;
	float		aimh_next_sanity_time;
	float		aimh_bad_aim_since;
	float		aimh_recover_until;
	float		aimh_acquire_until;
	int			aimh_last_sanity_enemy;
	int			aimh_sanity_miss_streak;
	float		aimh_aim_skill;
	float		aimh_aim_accuracy;
	float		aimh_last_goal_pitch;
	float		aimh_last_goal_yaw;
	float		aimh_last_goal_time;
	float		aimh_smooth_goal_pitch;
	float		aimh_smooth_goal_yaw;
	float		aimh_pursuit_pitch_off;
	float		aimh_pursuit_yaw_off;
	float		aimh_pursuit_set_time;
	float		aimh_true_goal_pitch;
	float		aimh_true_goal_yaw;
	float		aimh_tracked_ideal_pitch;
	float		aimh_tracked_ideal_yaw;
	vec3_t		aimh_combat_target;
	qboolean	aimh_hold_fire;		/* suppressive fire: +attack each input frame */
	vec3_t		aimh_rail_lead_point;	/* lead-and-wait intercept aim (rail) */
	qboolean	aimh_rail_lead_valid;
	vec3_t		aimh_rail_smooth_vel;	/* world horiz vel (smoothed, rail intercept) */
	vec3_t		aimh_rail_last_origin;
	float		aimh_rail_vel_sample_time;
	qboolean	aimh_rail_vel_valid;
	float		aimh_shot_press_since;	/* slow weapons: engage without firing (shot urgency) */
	int			aimh_shot_press_weapon;
	vec3_t		aimh_prev_aimtarget;	/* prior think aimtarget (MG/LG vel estimate) */
	vec3_t		aimh_track_vel;		/* blended travel vel (MG/LG lead) */
	vec3_t		aimh_track_offset;	/* aimtarget minus enemy origin at last think */
	float		aimh_prev_aimtarget_time;
	float		aimh_aimtarget_sample_time;
	qboolean	aimh_prev_aimtarget_valid;
	float		aimh_recal_lead_scale;	/* LG hit-feedback lead trim (1.0 = nominal; MG frozen) */
	float		aimh_recal_next_time;	/* next observe/adjust window */
	float		aimh_recal_fire_since;	/* when current suppressive burst started */
	int			aimh_recal_last_hits;	/* PERS_HITS latch at last recal window */
	vec3_t		aimh_mg_lag_point;	/* machinegun: one-pole lagged pursuit point */
	float		aimh_mg_lag_time;
	qboolean	aimh_mg_lag_valid;
	float		aimh_mg_vel_hold_until;	/* keep prior track vel across a strafe flip */
	float		aimh_mg_focus;		/* 1 = on the live point, 0 = full pursuit lag */
	float		aimh_mg_focus_goal;
	float		aimh_mg_focus_tau;	/* ease speed of the current focus phase */
	float		aimh_mg_focus_next;	/* when to start the next focus phase */
	qboolean	aimh_mg_focus_high;
	float		aimh_noise_sign[2];		/* persistent noise direction per axis (±1) */
	/* ---- end BOT AIM HARNESS ---- */

	/* ---- BOT MOVE HARNESS: ai_bot_move_harness.c ---- */
	int			movej_moveresult_flags;	/* last think: botlib MOVERESULT_* */
	float		movej_bypass_until;		/* brief latch after MOVEMENTVIEWSET (air) */
	vec3_t		movej_move_viewangles;	/* last botlib movement ideal_viewangles */
	vec3_t		movej_rj_spot;			/* rocket-jump reach start */
	vec3_t		movej_air_dest;			/* goal origin / reach end while airborne */
	vec3_t		movej_air_steer;		/* horizontal steer dir latched at fire */
	vec3_t		movej_movedir;			/* last botlib horizontal movedir */
	int			movej_travel_type;		/* TRAVEL_ROCKETJUMP / BFGJUMP while active */
	int			movej_rj_weapon;		/* weapon botlib selected for movement */
	qboolean	movej_rj_active;
	qboolean	movej_on_rj_travel;		/* last think moveresult was RJ/BFG travel */
	qboolean	movej_rj_fired;
	qboolean	movej_rj_was_airborne;	/* true after leaving ground post-fire */
	vec3_t		movej_rj_fire_view;		/* down-aim latched at fire; held during prep */
	float		movej_rj_prep_view_until;	/* keep fire view + attack until RL fires */
	float		movej_no_walkoff_until;		/* strip TFL_WALKOFFLEDGE from routing */
	float		movej_walkoff_allow_until;	/* escape: temporarily allow walkoff routing */
	vec3_t		movej_walkoff_abort_origin;	/* last risky walkoff abort position */
	int			movej_walkoff_abort_count;	/* aborts near origin within window */
	float		movej_walkoff_abort_window;	/* start of abort count window */
	float		movej_urgent_health_until;	/* prioritize health pickups */
	/* ---- end BOT MOVE HARNESS ---- */

	/* ---- BOT SMART WEAPON SELECT (v1): ai_weapon_select.c — remove to revert ---- */
	float		wps_next_eval_time;
	float		wps_next_roam_eval_time;
	float		wps_enhanced_latch_until;	/* no fight weapon re-eval until this time */
	float		wps_last_switch_time;
	float		wps_last_enemy_dist;		/* last fight-eval enemy distance */
	int			wps_last_chosen_weapon;
	int			wps_desired_weapon;
	float		wps_desire_strength;
	/* ---- end BOT SMART WEAPON SELECT ---- */

	/* ---- BOT TACTICAL AI: ai_bot_tactics.c — remove this block to revert ---- */
	int			tact_pending;
	int			tact_evt_attacker;
	int			tact_evt_damage;
	int			tact_evt_mod;
	float		tact_last_hurt_time;
	/* ---- end BOT TACTICAL AI ---- */

	/* ---- BOT OPPONENT: ai_bot_opponent.c — remove this block to revert ---- */
	opponent_belief_t	opponent_belief;
	/* ---- end BOT OPPONENT ---- */

	/* ---- BOT POSITION: ai_bot_position.c — remove this block to revert ---- */
	float		pos_enemy_z_delta;    /* bot.z minus last-known enemy.z (0 = no enemy) */
	float		pos_last_high_z;      /* highest Z reached in recent BOTPOS_HIGH_DECAY_SEC */
	float		pos_high_sampled_at;  /* FloatTime() of last pos_last_high_z update */
	float		pos_ledge_peek_until; /* next stand/crouch toggle while ledge-holding */
	qboolean	pos_ledge_peek_crouch; /* current peek phase: crouched behind cover */
	qboolean	pos_item_harass_active; /* timing pursuit suspended for overlook fight */
	float		pos_route_audit_time; /* next mid-route elevation audit */
	int			pos_route_audit_goal; /* goal.number last audited; change resets timer */
	qboolean	pos_uplift_active;    /* short uplift waypoint on goal stack */
	float		pos_uplift_until;
	bot_goal_t	pos_uplift_goal;
	/* Ledge-seek: approach the nearest ledge edge above a below-enemy for overlook fire. */
	qboolean	pos_ledge_seek_active;  /* edge-approach goal is on goal stack */
	float		pos_ledge_seek_until;   /* seek expires (or enemy no longer below) */
	float		pos_ledge_seek_check_time; /* throttle: next eligibility re-eval */
	bot_goal_t	pos_ledge_seek_goal;    /* the edge waypoint pushed onto stack */
	/* ---- end BOT POSITION ---- */

	/* ---- BOT NAV GUARD: ai_bot_nav_guard.c ---- */
	float		nav_progress_time;
	vec3_t		nav_progress_origin;
	int			nav_ring_count;
	int			nav_ring_pos;
	int			nav_ring_areanum[BOTNAV_RING_SAMPLES];
	vec3_t		nav_ring_origin[BOTNAV_RING_SAMPLES];
	float		nav_next_ring_sample;
	float		nav_breakout_cooldown_until;
	vec3_t		nav_exile_origin;		/* last loop pocket — avoid-spot center */
	float		nav_exile_until;
	float		nav_exile_since;		/* when this exile began (egress grace) */
	float		nav_exile_radius;
	int			nav_exile_count;		/* consecutive breakouts in same region */
	int			nav_exile_egressed;		/* 1 once bot left pocket — then ban re-entry */
	int			nav_goal_watch_number;	/* goal number for travel-progress watch */
	int			nav_goal_watch_best;	/* best (lowest) AAS travel seen */
	float		nav_goal_watch_since;	/* when best was last improved */
	float		nav_stuck_debug_next;	/* throttle for bot_navstuck_debug */
	/* ---- end BOT NAV GUARD ---- */

	/* ---- BOT SMACK: ai_bot_smack.c ---- */
	int			smack_flags;
	float		smack_next_time;
	float		smack_ragequit_time;
	float		smack_glhf_time;		/* level.time (ms) to say gl/hf; 0 = unscheduled */
	float		smack_next_action;		/* level.time (ms) before forfeit / lobby vote rolls */
	int			smack_vote_kind;
	float		smack_vote_time;
	int			smack_vote_target;
	/* ---- end BOT SMACK ---- */

	/* ---- BOT ELIM SEEK: ai_bot_elim_seek.c ---- */
	vec3_t		elim_clue_origin;
	float		elim_clue_time;
	int			elim_clue_client;
	float		elim_next_roam_time;
	vec3_t		elim_clue_sticky_origin;	/* finale: reduce loop flip-flop */
	float		elim_clue_lock_until;
	qboolean	elim_seek_active;
	float		elim_seek_until;
	bot_goal_t	elim_seek_goal;
	/* ---- end BOT ELIM SEEK ---- */
} bot_state_t;

//resets the whole bot state
void BotResetState(bot_state_t *bs);
//returns the number of bots in the game
int NumBots(void);
//returns info about the entity
void BotEntityInfo(int entnum, aas_entityinfo_t *info);

extern float floattime;
#define FloatTime() floattime

// from the game source
void	QDECL BotAI_Print(int type, char *fmt, ...);
void	QDECL QDECL BotAI_BotInitialChat( bot_state_t *bs, char *type, ... );
void	BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
int		BotAI_GetClientState( int clientNum, playerState_t *state );
int		BotAI_GetEntityState( int entityNum, entityState_t *state );
int		BotAI_GetSnapshotEntity( int clientNum, int sequence, entityState_t *state );
int		BotTeamLeader(bot_state_t *bs);
