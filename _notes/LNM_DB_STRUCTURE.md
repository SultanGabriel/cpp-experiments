
=== DATABASE SUMMARY ===
File: /mnt/s/Projects/sx-world-sphere/little_navmap_msfs24.sqlite
SQLite version: 3.40.1
Tables/views: 31

=== TABLE ROW COUNTS ===
airport                                  83098
airport_file                             83098
airport_msa                              0
airway                                   93249
approach                                 102987
approach_leg                             535736
apron                                    0
bgl_file                                 1
boundary                                 0
com                                      31209
helipad                                  64200
holding                                  0
ils                                      4284
magdecl                                  1
marker                                   0
metadata                                 1
mora_grid                                0
nav_search                               256918
ndb                                      3385
parking                                  302480
runway                                   47080
runway_end                               94160
scenery_area                             1
script                                   0
start                                    157893
taxi_path                                2529827
transition                               105365
transition_leg                           325409
translation                              0
vor                                      4908
waypoint                                 256495

=== RELEVANT AVIATION TABLES / COLUMNS ===

airport
  - column:airport:airport_id
  - column:approach:num_approach
  - column:helipad:num_helipad
  - column:ils:num_runway_end_ils
  - column:parking:largest_parking_gate
  - column:parking:largest_parking_ramp
  - column:parking:num_parking_cargo
  - column:parking:num_parking_ga_ramp
  - column:parking:num_parking_gate
  - column:parking:num_parking_mil_cargo
  - column:parking:num_parking_mil_combat
  - column:runway:longest_runway_heading
  - column:runway:longest_runway_length
  - column:runway:longest_runway_surface
  - column:runway:longest_runway_width
  - column:runway:num_runway_end_als
  - column:runway:num_runway_end_closed
  - column:runway:num_runway_end_ils
  - column:runway:num_runway_end_vasi
  - column:runway:num_runway_hard
  - column:runway:num_runway_light
  - column:runway:num_runway_soft
  - column:runway:num_runway_water
  - column:runway:num_runways
  - column:transition:transition_altitude
  - column:transition:transition_level
  - table:airport

airport_file
  - column:airport:airport_file_id
  - table:airport

airport_msa
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:airport:airport_msa_id
  - column:vor:vor_dme_only
  - column:vor:vor_has_dme
  - column:vor:vor_type
  - table:airport

airway
  - column:airway:airway_fragment_no
  - column:airway:airway_id
  - column:airway:airway_name
  - column:airway:airway_type
  - column:route:route_type
  - column:waypoint:from_waypoint_id
  - column:waypoint:to_waypoint_id
  - table:airway

approach
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:airport:fix_airport_ident
  - column:approach:approach_id
  - column:runway:runway_end_id
  - column:runway:runway_name
  - table:approach

approach_leg
  - column:airport:fix_airport_ident
  - column:approach:approach_fix_type
  - column:approach:approach_id
  - column:approach:approach_leg_id
  - table:approach

apron
  - column:airport:airport_id

com
  - column:airport:airport_id

helipad
  - column:airport:airport_id
  - column:helipad:helipad_id
  - table:helipad

holding
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:vor:vor_dme_only
  - column:vor:vor_has_dme
  - column:vor:vor_type

ils
  - column:airport:loc_airport_ident
  - column:ils:ils_id
  - column:runway:loc_runway_end_id
  - column:runway:loc_runway_name
  - table:ils

nav_search
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:airway:waypoint_num_jet_airway
  - column:airway:waypoint_num_victor_airway
  - column:ndb:ndb_id
  - column:vor:vor_id
  - column:waypoint:waypoint_id
  - column:waypoint:waypoint_nav_id
  - column:waypoint:waypoint_num_jet_airway
  - column:waypoint:waypoint_num_victor_airway

ndb
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:ndb:ndb_id
  - table:ndb

parking
  - column:airport:airport_id
  - column:parking:parking_id
  - table:parking

runway
  - column:airport:airport_id
  - column:runway:runway_id
  - table:runway

runway_end
  - column:ils:has_reils
  - column:ils:ils_ident
  - column:runway:runway_end_id
  - table:runway

start
  - column:airport:airport_id
  - column:runway:runway_end_id
  - column:runway:runway_name

taxi_path
  - column:airport:airport_id

transition
  - column:airport:dme_airport_ident
  - column:airport:fix_airport_ident
  - column:approach:approach_id
  - column:transition:transition_id
  - table:transition

transition_leg
  - column:airport:fix_airport_ident
  - column:approach:approach_fix_type
  - column:transition:transition_id
  - column:transition:transition_leg_id
  - table:transition

vor
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:vor:vor_id
  - table:vor

waypoint
  - column:airport:airport_id
  - column:airport:airport_ident
  - column:airway:num_jet_airway
  - column:airway:num_victor_airway
  - column:waypoint:waypoint_id
  - table:waypoint

=== TABLE COLUMNS ===

[airport] rows=83098
  - airport_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - ident : varchar(10) NOT_NULL
  - icao : varchar(10)
  - iata : varchar(10)
  - faa : varchar(10)
  - local : varchar(10)
  - name : varchar(50)
  - city : varchar(50)
  - state : varchar(50)
  - country : varchar(50)
  - region : varchar(4)
  - flatten : INTEGER
  - type : INTEGER
  - fuel_flags : INTEGER NOT_NULL
  - has_avgas : INTEGER NOT_NULL
  - has_jetfuel : INTEGER NOT_NULL
  - has_tower_object : INTEGER NOT_NULL
  - tower_frequency : INTEGER
  - atis_frequency : INTEGER
  - awos_frequency : INTEGER
  - asos_frequency : INTEGER
  - unicom_frequency : INTEGER
  - is_closed : INTEGER NOT_NULL
  - is_military : INTEGER NOT_NULL
  - is_addon : INTEGER NOT_NULL
  - num_com : INTEGER NOT_NULL
  - num_parking_gate : INTEGER NOT_NULL
  - num_parking_ga_ramp : INTEGER NOT_NULL
  - num_parking_cargo : INTEGER NOT_NULL
  - num_parking_mil_cargo : INTEGER NOT_NULL
  - num_parking_mil_combat : INTEGER NOT_NULL
  - num_approach : INTEGER NOT_NULL
  - num_runway_hard : INTEGER NOT_NULL
  - num_runway_soft : INTEGER NOT_NULL
  - num_runway_water : INTEGER NOT_NULL
  - num_runway_light : INTEGER NOT_NULL
  - num_runway_end_closed : INTEGER NOT_NULL
  - num_runway_end_vasi : INTEGER NOT_NULL
  - num_runway_end_als : INTEGER NOT_NULL
  - num_runway_end_ils : INTEGER
  - num_apron : INTEGER NOT_NULL
  - num_taxi_path : INTEGER NOT_NULL
  - num_helipad : INTEGER NOT_NULL
  - num_jetway : INTEGER NOT_NULL
  - num_starts : INTEGER NOT_NULL
  - longest_runway_length : INTEGER NOT_NULL
  - longest_runway_width : INTEGER NOT_NULL
  - longest_runway_heading : double NOT_NULL
  - longest_runway_surface : varchar(15)
  - num_runways : INTEGER NOT_NULL
  - largest_parking_ramp : varchar(20)
  - largest_parking_gate : varchar(20)
  - rating : INTEGER NOT_NULL
  - is_3d : INTEGER NOT_NULL
  - scenery_local_path : varchar(250)
  - bgl_filename : varchar(300)
  - left_lonx : double NOT_NULL
  - top_laty : double NOT_NULL
  - right_lonx : double NOT_NULL
  - bottom_laty : double NOT_NULL
  - mag_var : double NOT_NULL
  - tower_altitude : INTEGER
  - tower_lonx : double
  - tower_laty : double
  - transition_altitude : double
  - transition_level : double
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[airport_file] rows=83098
  - airport_file_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - ident : varchar(4) NOT_NULL

[airport_msa] rows=0
  - airport_msa_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - airport_id : INTEGER
  - airport_ident : varchar(5)
  - nav_id : INTEGER
  - nav_ident : varchar(5)
  - nav_type : varchar(15)
  - vor_type : varchar(2)
  - vor_dme_only : INTEGER
  - vor_has_dme : INTEGER
  - region : varchar(2)
  - multiple_code : varchar(1)
  - true_bearing : INTEGER
  - mag_var : double
  - left_lonx : double
  - top_laty : double
  - right_lonx : double
  - bottom_laty : double
  - radius : double NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL
  - geometry : BLOB

[airway] rows=93249
  - airway_id : INTEGER PK
  - airway_name : varchar(5) NOT_NULL
  - airway_type : varchar(15) NOT_NULL
  - route_type : varchar(5)
  - airway_fragment_no : INTEGER NOT_NULL
  - sequence_no : INTEGER NOT_NULL
  - from_waypoint_id : INTEGER NOT_NULL
  - to_waypoint_id : INTEGER NOT_NULL
  - direction : varchar(1)
  - minimum_altitude : INTEGER
  - maximum_altitude : INTEGER
  - left_lonx : double NOT_NULL
  - top_laty : double NOT_NULL
  - right_lonx : double NOT_NULL
  - bottom_laty : double NOT_NULL
  - from_lonx : double NOT_NULL
  - from_laty : double NOT_NULL
  - to_lonx : double NOT_NULL
  - to_laty : double NOT_NULL

[approach] rows=102987
  - approach_id : INTEGER PK
  - airport_id : INTEGER
  - runway_end_id : INTEGER
  - arinc_name : varchar(6)
  - airport_ident : varchar(4)
  - runway_name : varchar(10)
  - type : varchar(25) NOT_NULL
  - suffix : varchar(1)
  - has_gps_overlay : INTEGER NOT_NULL
  - has_vertical_angle : INTEGER
  - has_rnp : INTEGER
  - fix_type : varchar(25)
  - fix_ident : varchar(5)
  - fix_region : varchar(2)
  - fix_airport_ident : varchar(4)
  - aircraft_category : varchar(4)
  - altitude : INTEGER
  - heading : double
  - missed_altitude : INTEGER

[approach_leg] rows=535736
  - approach_leg_id : INTEGER PK
  - approach_id : INTEGER NOT_NULL
  - is_missed : INTEGER NOT_NULL
  - type : varchar(10)
  - arinc_descr_code : varchar(25)
  - approach_fix_type : varchar(1)
  - alt_descriptor : varchar(10)
  - turn_direction : varchar(10)
  - rnp : double
  - fix_type : varchar(25)
  - fix_ident : varchar(5)
  - fix_region : varchar(2)
  - fix_airport_ident : varchar(4)
  - fix_lonx : double
  - fix_laty : double
  - recommended_fix_type : varchar(25)
  - recommended_fix_ident : varchar(5)
  - recommended_fix_region : varchar(2)
  - recommended_fix_lonx : double
  - recommended_fix_laty : double
  - is_flyover : INTEGER NOT_NULL
  - is_true_course : INTEGER NOT_NULL
  - course : double
  - distance : double
  - time : double
  - theta : double
  - rho : double
  - altitude1 : double
  - altitude2 : double
  - speed_limit_type : varchar(2)
  - speed_limit : INTEGER
  - vertical_angle : double

[apron] rows=0
  - apron_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - surface : varchar(15)
  - is_draw_surface : INTEGER NOT_NULL
  - is_draw_detail : INTEGER NOT_NULL
  - vertices : BLOB
  - vertices2 : BLOB
  - triangles : BLOB
  - geometry : BLOB

[bgl_file] rows=1
  - bgl_file_id : INTEGER PK
  - scenery_area_id : INTEGER NOT_NULL
  - bgl_create_time : INTEGER NOT_NULL
  - file_modification_time : INTEGER NOT_NULL
  - filepath : varchar(1000)
  - filename : varchar(250)
  - size : INTEGER NOT_NULL
  - comment : varchar(1000)

[boundary] rows=0
  - boundary_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - type : varchar(15)
  - name : varchar(250)
  - description : varchar(250)
  - restrictive_designation : varchar(20)
  - restrictive_type : varchar(20)
  - multiple_code : varchar(5)
  - time_code : varchar(5)
  - com_type : varchar(30)
  - com_frequency : INTEGER
  - com_name : varchar(50)
  - min_altitude_type : varchar(15)
  - max_altitude_type : varchar(15)
  - min_altitude : INTEGER
  - max_altitude : INTEGER
  - max_lonx : double NOT_NULL
  - max_laty : double NOT_NULL
  - min_lonx : double NOT_NULL
  - min_laty : double NOT_NULL
  - geometry : BLOB

[com] rows=31209
  - com_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - type : varchar(30)
  - frequency : INTEGER NOT_NULL
  - name : varchar(50)

[helipad] rows=64200
  - helipad_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - start_id : INTEGER
  - surface : varchar(15)
  - type : varchar(10)
  - length : double NOT_NULL
  - width : double NOT_NULL
  - heading : double NOT_NULL
  - is_transparent : INTEGER NOT_NULL
  - is_closed : INTEGER NOT_NULL
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[holding] rows=0
  - holding_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - airport_id : INTEGER
  - airport_ident : varchar(5)
  - nav_id : INTEGER
  - nav_ident : varchar(5)
  - nav_type : varchar(2)
  - vor_type : varchar(2)
  - vor_dme_only : INTEGER
  - vor_has_dme : INTEGER
  - name : varchar(50)
  - region : varchar(2)
  - mag_var : double
  - course : double NOT_NULL
  - turn_direction : varchar(1) NOT_NULL
  - leg_length : double
  - leg_time : double
  - minimum_altitude : double
  - maximum_altitude : double
  - speed_limit : INTEGER
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[ils] rows=4284
  - ils_id : INTEGER PK
  - ident : varchar(5)
  - name : varchar(50)
  - region : varchar(2)
  - type : varchar(1)
  - perf_indicator : varchar(10)
  - provider : varchar(10)
  - frequency : INTEGER
  - range : INTEGER
  - mag_var : double NOT_NULL
  - has_backcourse : INTEGER NOT_NULL
  - dme_range : INTEGER
  - dme_altitude : INTEGER
  - dme_lonx : double
  - dme_laty : double
  - gs_range : INTEGER
  - gs_pitch : double
  - gs_altitude : INTEGER
  - gs_lonx : double
  - gs_laty : double
  - loc_runway_end_id : INTEGER
  - loc_airport_ident : varchar(4)
  - loc_runway_name : varchar(10)
  - loc_heading : double
  - loc_width : double
  - end1_lonx : double
  - end1_laty : double
  - end_mid_lonx : double
  - end_mid_laty : double
  - end2_lonx : double
  - end2_laty : double
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[magdecl] rows=1
  - magdecl_id : INTEGER PK
  - reference_time : INTEGER NOT_NULL
  - mag_var : BLOB

[marker] rows=0
  - marker_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - ident : varchar(5)
  - region : varchar(2)
  - type : varchar(15)
  - heading : double NOT_NULL
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[metadata] rows=1
  - db_version_major : INTEGER NOT_NULL
  - db_version_minor : INTEGER NOT_NULL
  - last_load_timestamp : varchar(100)
  - has_sid_star : INTEGER
  - airac_cycle : varchar(10)
  - valid_through : varchar(10)
  - data_source : varchar(10)
  - compiler_version : varchar(1000)
  - properties : varchar(2000)

[mora_grid] rows=0
  - mora_grid_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - version : INTEGER NOT_NULL
  - lonx_columns : INTEGER NOT_NULL
  - laty_rows : INTEGER NOT_NULL
  - geometry : BLOB NOT_NULL

[nav_search] rows=256918
  - nav_search_id : INTEGER PK
  - waypoint_id : INTEGER
  - waypoint_nav_id : INTEGER
  - vor_id : INTEGER
  - ndb_id : INTEGER
  - file_id : INTEGER NOT_NULL
  - airport_id : INTEGER
  - airport_ident : varchar(4)
  - ident : varchar(5)
  - name : varchar(50)
  - region : varchar(2)
  - range : INTEGER
  - type : varchar(15)
  - nav_type : varchar(15)
  - arinc_type : varchar(4)
  - frequency : INTEGER
  - channel : varchar(10)
  - waypoint_num_victor_airway : INTEGER
  - waypoint_num_jet_airway : INTEGER
  - scenery_local_path : varchar(250)
  - bgl_filename : varchar(300)
  - mag_var : double NOT_NULL
  - altitude : INTEGER
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[ndb] rows=3385
  - ndb_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - ident : varchar(5)
  - name : varchar(50)
  - region : varchar(2)
  - airport_id : INTEGER
  - airport_ident : varchar(4)
  - type : varchar(15)
  - frequency : INTEGER NOT_NULL
  - range : INTEGER
  - mag_var : double NOT_NULL
  - altitude : INTEGER
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[parking] rows=302480
  - parking_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - type : varchar(20)
  - pushback : varchar(5)
  - name : varchar(15)
  - number : INTEGER NOT_NULL
  - suffix : varchar(5)
  - airline_codes : TEXT
  - radius : double
  - heading : double
  - has_jetway : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[runway] rows=47080
  - runway_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - primary_end_id : INTEGER NOT_NULL
  - secondary_end_id : INTEGER NOT_NULL
  - surface : varchar(15)
  - smoothness : double
  - shoulder : varchar(15)
  - length : double NOT_NULL
  - width : double NOT_NULL
  - heading : double NOT_NULL
  - pattern_altitude : INTEGER NOT_NULL
  - marking_flags : INTEGER NOT_NULL
  - edge_light : varchar(15)
  - center_light : varchar(15)
  - has_center_red : INTEGER NOT_NULL
  - primary_lonx : double NOT_NULL
  - primary_laty : double NOT_NULL
  - secondary_lonx : double NOT_NULL
  - secondary_laty : double NOT_NULL
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[runway_end] rows=94160
  - runway_end_id : INTEGER PK
  - name : varchar(10) NOT_NULL
  - end_type : varchar(1) NOT_NULL
  - offset_threshold : double NOT_NULL
  - blast_pad : double NOT_NULL
  - overrun : double NOT_NULL
  - left_vasi_type : varchar(15)
  - left_vasi_pitch : double
  - right_vasi_type : varchar(15)
  - right_vasi_pitch : double
  - has_closed_markings : INTEGER NOT_NULL
  - has_stol_markings : INTEGER NOT_NULL
  - is_takeoff : INTEGER NOT_NULL
  - is_landing : INTEGER NOT_NULL
  - is_pattern : varchar(10) NOT_NULL
  - app_light_system_type : varchar(15)
  - has_end_lights : INTEGER NOT_NULL
  - has_reils : INTEGER NOT_NULL
  - has_touchdown_lights : INTEGER NOT_NULL
  - num_strobes : INTEGER
  - ils_ident : varchar(10)
  - heading : double NOT_NULL
  - altitude : INTEGER
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[scenery_area] rows=1
  - scenery_area_id : INTEGER PK
  - number : INTEGER NOT_NULL
  - layer : INTEGER NOT_NULL
  - title : varchar(250) NOT_NULL
  - remote_path : varchar(250)
  - local_path : varchar(250)
  - active : INTEGER NOT_NULL
  - required : INTEGER NOT_NULL
  - exclude : varchar(50)

[script] rows=0
  - script_id : INTEGER PK
  - statement : varchar(4096)

[start] rows=157893
  - start_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - runway_end_id : INTEGER
  - runway_name : varchar(10)
  - type : varchar(10)
  - heading : double NOT_NULL
  - number : INTEGER
  - altitude : INTEGER NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[taxi_path] rows=2529827
  - taxi_path_id : INTEGER PK
  - airport_id : INTEGER NOT_NULL
  - type : varchar(15)
  - surface : varchar(15)
  - width : double NOT_NULL
  - name : varchar(20)
  - is_draw_surface : INTEGER NOT_NULL
  - is_draw_detail : INTEGER NOT_NULL
  - start_type : varchar(15)
  - start_dir : varchar(15)
  - start_lonx : double NOT_NULL
  - start_laty : double NOT_NULL
  - end_type : varchar(15)
  - end_dir : varchar(15)
  - end_lonx : double NOT_NULL
  - end_laty : double NOT_NULL

[transition] rows=105365
  - transition_id : INTEGER PK
  - approach_id : INTEGER NOT_NULL
  - type : varchar(25) NOT_NULL
  - fix_type : varchar(25)
  - fix_ident : varchar(5)
  - fix_region : varchar(2)
  - fix_airport_ident : varchar(4)
  - aircraft_category : varchar(4)
  - altitude : INTEGER
  - dme_ident : varchar(5)
  - dme_region : varchar(2)
  - dme_airport_ident : varchar(5)
  - dme_radial : double
  - dme_distance : INTEGER

[transition_leg] rows=325409
  - transition_leg_id : INTEGER PK
  - transition_id : INTEGER NOT_NULL
  - type : varchar(10) NOT_NULL
  - arinc_descr_code : varchar(25)
  - approach_fix_type : varchar(1)
  - alt_descriptor : varchar(10)
  - turn_direction : varchar(10)
  - rnp : double
  - fix_type : varchar(25)
  - fix_ident : varchar(5)
  - fix_region : varchar(2)
  - fix_airport_ident : varchar(4)
  - fix_lonx : double
  - fix_laty : double
  - recommended_fix_type : varchar(25)
  - recommended_fix_ident : varchar(5)
  - recommended_fix_region : varchar(2)
  - recommended_fix_lonx : double
  - recommended_fix_laty : double
  - is_flyover : INTEGER NOT_NULL
  - is_true_course : INTEGER NOT_NULL
  - course : double
  - distance : double
  - time : double
  - theta : double
  - rho : double
  - altitude1 : double
  - altitude2 : double
  - speed_limit_type : varchar(2)
  - speed_limit : INTEGER
  - vertical_angle : double

[translation] rows=0
  - translation_id : INTEGER PK
  - language : varchar(50) NOT_NULL
  - key : varchar(250) NOT_NULL
  - text : varchar(250) NOT_NULL

[vor] rows=4908
  - vor_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - ident : varchar(5)
  - name : varchar(50)
  - region : varchar(2)
  - airport_id : INTEGER
  - airport_ident : varchar(4)
  - type : varchar(15)
  - frequency : INTEGER
  - channel : varchar(5)
  - range : INTEGER
  - mag_var : double
  - dme_only : INTEGER NOT_NULL
  - dme_altitude : INTEGER
  - dme_lonx : double
  - dme_laty : double
  - altitude : INTEGER
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

[waypoint] rows=256495
  - waypoint_id : INTEGER PK
  - file_id : INTEGER NOT_NULL
  - nav_id : INTEGER
  - ident : varchar(5) NOT_NULL
  - name : varchar(50)
  - region : varchar(2)
  - airport_id : INTEGER
  - airport_ident : varchar(4)
  - artificial : INTEGER
  - type : varchar(15)
  - arinc_type : varchar(4)
  - num_victor_airway : INTEGER NOT_NULL
  - num_jet_airway : INTEGER NOT_NULL
  - mag_var : double NOT_NULL
  - lonx : double NOT_NULL
  - laty : double NOT_NULL

JSON written to: lnm_schema_dump.json
