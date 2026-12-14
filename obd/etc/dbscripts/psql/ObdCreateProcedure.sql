-- DROP PROCEDURE col_sel_proc(in varchar, in numeric, in numeric, inout numeric);

CREATE OR REPLACE PROCEDURE col_sel_proc(IN in_col character varying, IN in_index numeric, IN in_rp_id numeric, INOUT out_nxt_intrvl numeric)
 LANGUAGE plpgsql
 SECURITY DEFINER
AS $procedure$
DECLARE

var_min   numeric DEFAULT 0;
BEGIN
RAISE NOTICE 'COMMING TO CALL_SEL_PROC';
      IF in_index < 5
      THEN
         in_index := in_index;
      ELSE
         in_index := 5;
      END IF;
      RAISE NOTICE 'c in_index %',in_index;
      IF (in_col = 'NO_ANSWER_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
RAISE NOTICE 'NO_ANSWER_AT 1';
               SELECT NO_ANSWER_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE   RETRY_POLICY_ID = in_rp_id;
                
            WHEN 2
            THEN
RAISE NOTICE 'NO_ANSWER_AT 2';
               SELECT NO_ANSWER_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
            WHEN 3
            THEN
RAISE NOTICE 'NO_ANSWER_AT 3';
               SELECT NO_ANSWER_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
            WHEN 4
            THEN
RAISE NOTICE 'NO_ANSWER_AT 4';
               SELECT NO_ANSWER_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
            WHEN 5
            THEN
RAISE NOTICE 'NO_ANSWER_AT 5';
               SELECT NO_ANSWER_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
         END CASE;
      END IF;

      IF (in_col = 'NOT_REACH_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
RAISE NOTICE 'NOT_REACH_AT 1';
               SELECT NOT_REACH_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 2
            THEN
RAISE NOTICE 'NOT_REACH_AT 2';
               SELECT NOT_REACH_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 3
            THEN
RAISE NOTICE 'NOT_REACH_AT 3';
               SELECT NOT_REACH_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 4
            THEN
RAISE NOTICE 'NOT_REACH_AT 4';
               SELECT NOT_REACH_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 5
            THEN
RAISE NOTICE 'NOT_REACH_AT 5';
               SELECT NOT_REACH_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
         END CASE;
      END IF;
      IF (in_col = 'SUBS_BUSY_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
RAISE NOTICE 'SUBS_BUSY_AT 1';
               SELECT SUBS_BUSY_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 2
            THEN
RAISE NOTICE 'SUBS_BUSY_AT 2';
               SELECT SUBS_BUSY_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 3
            THEN
RAISE NOTICE 'SUBS_BUSY_AT 3';
               SELECT SUBS_BUSY_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 4
            THEN
RAISE NOTICE 'SUBS_BUSY_AT 4';
               SELECT SUBS_BUSY_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 5
            THEN
RAISE NOTICE 'SUBS_BUSY_AT 5';
               SELECT SUBS_BUSY_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
         END CASE;
      END IF;

      IF (in_col = 'SWITCH_OFF_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
RAISE NOTICE 'SWITCH_OFF_AT 1';
               SELECT SWITCH_OFF_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 2
            THEN
RAISE NOTICE 'SWITCH_OFF_AT 2';
               SELECT SWITCH_OFF_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 3
            THEN
RAISE NOTICE 'SWITCH_OFF_AT 3';
               SELECT SWITCH_OFF_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 4
            THEN
RAISE NOTICE 'SWITCH_OFF_AT 4';
               SELECT SWITCH_OFF_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
            WHEN 5
            THEN
RAISE NOTICE 'SWITCH_OFF_AT 5';
               SELECT SWITCH_OFF_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
         END CASE;
      END IF;
EXCEPTION WHEN OTHERS THEN
    RAISE NOTICE 'Error occurred: %', SQLERRM;
   END;
$procedure$
;

-- DROP FUNCTION get_next_priority();

CREATE OR REPLACE FUNCTION get_next_priority()
 RETURNS void
 LANGUAGE plpgsql
AS $function$
DECLARE
    max_levels INT := 2;
    level0 INT := 0;
    level1 INT := 0;
    level2 INT := 0;
    level3 INT := 0;
    levelIncl INT := 3;
    lastLevelIncl INT := 4;

    sid INT := 0;
    cid INT := 0;
    pr INT := 0;

    levels TEXT := '3';
    query TEXT;
    rec RECORD;
BEGIN
    SELECT level_0, level_1, level_2, level_3
    INTO level0, level1, level2, level3
    FROM priority_levels;

    levelIncl := 3;

    LOOP
        levels := '3';

        IF level3 >= max_levels OR lastLevelIncl <= 3 THEN
            levels := levels || ',2';
            levelIncl := 2;

            IF level2 >= max_levels OR lastLevelIncl <= 2 THEN
                levels := levels || ',1';
                levelIncl := 1;

                IF level1 >= max_levels OR lastLevelIncl <= 1 THEN
                    levels := levels || ',0';
                    levelIncl := 0;
                END IF;
            END IF;
        END IF;

        query := FORMAT(
            'SELECT schedule_id, camp_id, priority
             FROM obd_schedule_test
             WHERE schedule_status = 0 AND priority IN (%s)
             AND start_time < CURRENT_TIMESTAMP
             ORDER BY priority, end_time
             LIMIT 1',
            levels
        );

        rec := NULL;
        EXECUTE query INTO rec;

        IF rec IS NOT NULL THEN
            sid := rec.schedule_id;
            cid := rec.camp_id;
            pr := rec.priority;
        ELSE
            sid := 0;
        END IF;


        IF sid <> 0 THEN
            IF pr = 0 THEN
                level0 := level0 + 1;
                level1 := 0;
                level2 := 0;
                level3 := 0;
            ELSIF pr = 1 THEN
                level1 := level1 + 1;
                level2 := 0;
                level3 := 0;
            ELSIF pr = 2 THEN
                level2 := level2 + 1;
                level3 := 0;
            ELSIF pr = 3 THEN
                level3 := level3 + 1;
            END IF;

            UPDATE priority_levels
            SET level_0 = level0,
                level_1 = level1,
                level_2 = level2,
                level_3 = level3;

            UPDATE obd_schedule_test
            SET schedule_status = 1
            WHERE schedule_id = sid;

            EXIT; -- exit the loop
        ELSE
            IF levelIncl <> 0 THEN
                lastLevelIncl := levelIncl;
            ELSE
                EXIT;
            END IF;
        END IF;
    END LOOP;

EXCEPTION
    WHEN OTHERS THEN
        RAISE NOTICE 'Error occurred in procedure: %', SQLERRM;
        RAISE;
END;
$function$
;


-- DROP PROCEDURE get_next_tf(in int2, in int2, in timestamp, out timestamp, out timestamp, out int2);

CREATE OR REPLACE PROCEDURE get_next_tf(IN i_client_id smallint, IN i_campid smallint, IN i_time_new timestamp without time zone, OUT o_st_time timestamp without time zone, OUT o_end_time timestamp without time zone, OUT o_valid_flg smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    OBD_MAX_SCHEDULING_DAYS SMALLINT := 7;

    v_camp_status SMALLINT := 0;
    v_gmt_tz_flg SMALLINT := 0;
    v_start_time TIMESTAMP := '0001-01-01 00:00:00';
    v_end_time TIMESTAMP := '0001-01-01 00:00:00';
    v_list_id SMALLINT := 0;
    v_camp_days_left SMALLINT := 0;
    v_hour_new INT := 0;
    v_next_st SMALLINT := 0;
    v_next_et SMALLINT := 0;
    v_next_tf SMALLINT := 0;
    v_date TIMESTAMP := NULL;
    v_day SMALLINT := 0;
    v_client_id SMALLINT := 0;
    v_curr_hour SMALLINT := 0;
    v_max_schedule_date TIMESTAMP := NULL;

    var_tz_flg SMALLINT := 0;
    var_holiday_flg SMALLINT := 0;
    var_cnt SMALLINT := 0;
    var_date TIMESTAMP := NULL;
    status SMALLINT;
    v_barring_et INT := 0;
    v_barring_st INT := 0;
BEGIN
    -- Initialize output
    o_valid_flg := 0;
    o_st_time := NULL;
    o_end_time := NULL;

    -- Load config values
    SELECT VALUE::INT INTO v_barring_et FROM IVR_CONFIG_MAIN WHERE CONFIG_KEY = 'SYS_OBD_BARRING_END_HOUR';
    SELECT VALUE::INT INTO v_barring_st FROM IVR_CONFIG_MAIN WHERE CONFIG_KEY = 'SYS_OBD_BARRING_START_HOUR';

    -- Set max schedule date
    v_max_schedule_date := CURRENT_DATE + (OBD_MAX_SCHEDULING_DAYS || ' days')::interval;

    -- Get campaign data
    SELECT CAMP_STATUS, LAUNCH_TIME, END_TIME, LIST_ID
    INTO v_camp_status, v_start_time, v_end_time, v_list_id
    FROM OBD_CAMPAIGN_MAST
    WHERE CAMP_ID = i_campid AND CLIENT_ID = i_client_id;

    -- Get flags
    SELECT TIME_ZONE_FLAG, HOLIDAY_FLAG
    INTO var_tz_flg, var_holiday_flg
    FROM OBD_CLIENT_MAST
    WHERE CLIENT_ID = i_client_id;

    -- Days left
    SELECT (v_end_time::DATE - i_time_new::DATE) INTO v_camp_days_left;

    -- Initialize dates
    v_date := i_time_new;
    var_date := v_date;

    -- --- HOLIDAY FLAG HANDLING ---
    IF var_holiday_flg = 1 THEN
        var_date := NULL;
        v_date := i_time_new;

        WHILE var_date IS NULL AND (v_max_schedule_date::DATE >= v_date::DATE AND v_camp_days_left >= var_cnt) LOOP
            SELECT a.HOLIDAY_DATE
            INTO var_date
            FROM HOLIDAY_MAST a
            JOIN HOLIDAY_DETAILS b ON a.HOLIDAY_ID = b.HOLIDAY_ID
            WHERE a.HOLIDAY_DATE::DATE = v_date::DATE
              AND b.CLIENT_ID = i_client_id;

            IF var_date IS NULL THEN
                var_date := v_date;
            ELSE
                v_date := v_date + INTERVAL '1 day';
                IF var_tz_flg = 0 THEN
                    v_date := v_date::DATE;
                END IF;
                var_cnt := var_cnt + 1;
                var_date := NULL;
            END IF;
        END LOOP;
    END IF;

    -- --- TIMEZONE FLAG HANDLING ---
    IF var_tz_flg = 1 THEN
        o_valid_flg := 0;
        SELECT EXTRACT(HOUR FROM var_date)::INT INTO v_hour_new;

        SELECT DATE_PART('day', i_time_new - var_date)::SMALLINT INTO v_day;

        IF v_day = 0 THEN
            -- First match for time zone window
            SELECT EXTRACT(HOUR FROM A.STARTTIME)::INT, EXTRACT(HOUR FROM A.ENDTIME)::INT, A.TZNO, B.CLIENT_ID
            INTO v_next_st, v_next_et, v_next_tf, v_client_id
            FROM TIME_ZONE_MAST A
            JOIN TIME_ZONE_DETAILS B ON A.TZNO = B.TZNO
            WHERE v_hour_new BETWEEN EXTRACT(HOUR FROM A.STARTTIME)::INT AND EXTRACT(HOUR FROM A.ENDTIME)::INT
              AND B.CLIENT_ID = i_client_id
              AND EXTRACT(HOUR FROM A.ENDTIME)::INT > v_hour_new;

            -- If no match, pick earliest
            IF v_next_tf = 0 THEN
                SELECT EXTRACT(HOUR FROM A.STARTTIME)::INT, EXTRACT(HOUR FROM A.ENDTIME)::INT, A.TZNO, B.CLIENT_ID
                INTO v_next_st, v_next_et, v_next_tf, v_client_id
                FROM TIME_ZONE_MAST A
                JOIN TIME_ZONE_DETAILS B ON A.TZNO = B.TZNO
                WHERE B.CLIENT_ID = i_client_id
                  AND EXTRACT(HOUR FROM A.STARTTIME)::INT > v_hour_new
                ORDER BY A.STARTTIME
                LIMIT 1;
            END IF;
        END IF;

        -- Next day case
        IF v_next_tf = 0 THEN
            IF v_camp_days_left > 0 THEN
                SELECT EXTRACT(HOUR FROM A.STARTTIME)::INT, EXTRACT(HOUR FROM A.ENDTIME)::INT, A.TZNO, B.CLIENT_ID
                INTO v_next_st, v_next_et, v_next_tf, v_client_id
                FROM TIME_ZONE_MAST A
                JOIN TIME_ZONE_DETAILS B ON A.TZNO = B.TZNO
                WHERE B.CLIENT_ID = i_client_id
                ORDER BY A.STARTTIME
                LIMIT 1;

                v_date := v_date + INTERVAL '1 day';
                o_st_time := DATE(v_date) + (v_next_st || ' hours')::INTERVAL;
                o_end_time := DATE(v_date) + (v_next_et || ' hours')::INTERVAL;

                o_valid_flg := 1;
                var_date := NULL;

                WHILE var_date IS NULL AND (v_max_schedule_date::DATE >= v_date::DATE AND v_camp_days_left >= var_cnt) LOOP
                    SELECT a.HOLIDAY_DATE
                    INTO var_date
                    FROM HOLIDAY_MAST a
                    JOIN HOLIDAY_DETAILS b ON a.HOLIDAY_ID = b.HOLIDAY_ID
                    WHERE a.HOLIDAY_DATE::DATE = v_date::DATE
                      AND b.CLIENT_ID = i_client_id;

                    IF var_date IS NULL THEN
                        var_date := v_date;
                        o_valid_flg := 1;
                    ELSE
                        v_date := v_date + INTERVAL '1 day';
                        var_cnt := var_cnt + 1;
                        var_date := NULL;
                        o_valid_flg := 2;
                    END IF;
                END LOOP;

                IF var_date IS NOT NULL AND o_valid_flg = 2 THEN
                    o_valid_flg := 0;
                    o_st_time := NULL;
                    o_end_time := NULL;
                    RETURN;
                ELSE
                    o_st_time := DATE(var_date) + (v_next_st || ' hours')::INTERVAL;
                    o_end_time := DATE(var_date) + (v_next_et || ' hours')::INTERVAL;
                    o_valid_flg := 1;
                    var_date := NULL;
                END IF;
            ELSE
                o_valid_flg := 0;
                o_st_time := NULL;
                o_end_time := NULL;
            END IF;
        ELSE
            -- current day in window
            o_st_time := DATE(v_date);
            o_end_time := DATE(v_date);
            SELECT EXTRACT(HOUR FROM v_date)::INT INTO v_curr_hour;

            IF v_curr_hour = v_next_st OR (v_curr_hour > v_next_st AND v_curr_hour < v_next_et) THEN
                o_st_time := v_date;
            ELSE
                o_st_time := o_st_time + (v_next_st || ' hours')::INTERVAL;
            END IF;

            o_end_time := o_end_time + (v_next_et || ' hours')::INTERVAL;
            o_valid_flg := 1;
        END IF;
    ELSE
        o_st_time := NULL;
        o_end_time := NULL;

        IF v_barring_et = v_barring_st THEN
            o_st_time := v_date;
            o_end_time := v_end_time;
            o_valid_flg := 1;
        ELSE
            CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(var_date, v_end_time, v_barring_st, v_barring_et, o_st_time, o_end_time, status);
            IF o_st_time IS NOT NULL AND o_end_time IS NOT NULL THEN
                o_valid_flg := 1;
            ELSE
                o_valid_flg := 0;
            END IF;
        END IF;
    END IF;
END;
$procedure$
;


-- DROP PROCEDURE obd_alert_on_accnt_expiry(in int2, inout int2);

CREATE OR REPLACE PROCEDURE obd_alert_on_accnt_expiry(IN i_client_id smallint, INOUT o_expiry_flg smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
 CLIENT_ACTIVE    SMALLINT := 0;
    CLIENT_INACTIVE  SMALLINT := 1;
    CLIENT_DELETED   SMALLINT := 2;
    CLIENT_SUSPENDED SMALLINT := 3;

var_cnt       smallint DEFAULT 0;
num_rows      smallint DEFAULT 0;
indx          smallint DEFAULT 0;
var_camp_id   smallint DEFAULT 0;
get_camp CURSOR FOR
            SELECT CAMP_ID
              FROM OBD_CAMPAIGN_MAST
             WHERE CLIENT_ID = i_client_id;

CAMP_EXPIRED SMALLINT:=6;
CAMP_CREATED SMALLINT:=0;
CAMP_SCHEDULED SMALLINT:=1;
CAMP_ACTIVE SMALLINT:=2;
CAMP_PAUSED SMALLINT:=4;
CAMP_RESCHEDULED SMALLINT:=9;
CAMP_RETRY_RESCHEDULED SMALLINT:=11;
SCH_EXPIRED SMALLINT:=5;

BEGIN


      SELECT count(*)
        INTO var_cnt
        FROM OBD_CLIENT_MAST
       WHERE     CLIENT_ID = i_client_id
             AND CLIENT_STATUS != CLIENT_INACTIVE
             AND EXPIRY_DATE <= CURRENT_TIMESTAMP;

      IF var_cnt = 1
      THEN
         o_expiry_flg := 1;
         UPDATE OBD_CLIENT_MAST
            SET CLIENT_STATUS = CLIENT_INACTIVE
          WHERE CLIENT_ID = i_client_id;
         UPDATE OBD_CAMPAIGN_MAST
            SET CAMP_STATUS = CAMP_EXPIRED
          WHERE CLIENT_ID = i_client_id
                AND CAMP_STATUS IN (CAMP_CREATED, CAMP_SCHEDULED, CAMP_ACTIVE, CAMP_PAUSED, CAMP_RESCHEDULED, CAMP_RETRY_RESCHEDULED);

         OPEN get_camp;

         num_rows = (SELECT FOUND_ROWS());

         WHILE   indx < num_rows
         LOOP
            FETCH get_camp INTO var_camp_id;

            UPDATE OBD_SCHEDULE
               SET SCHEDULE_STATUS = SCH_EXPIRED
             WHERE CAMP_ID = var_camp_id;

            indx := indx + 1;
         END LOOP;

         COMMIT;

         CLOSE get_camp;
      ELSE
         o_expiry_flg := 0;
      END IF;
   END;
$procedure$
;


-- DROP PROCEDURE obd_alert_on_accnt_expiry(in int4, inout int4);

CREATE OR REPLACE PROCEDURE obd_alert_on_accnt_expiry(IN i_client_id integer, INOUT o_expiry_flg integer)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    -- Client Status Constants
    CLIENT_ACTIVE    SMALLINT := 0;
    CLIENT_INACTIVE  SMALLINT := 1;
    CLIENT_DELETED   SMALLINT := 2;
    CLIENT_SUSPENDED SMALLINT := 3;

    -- Campaign Status Constants
    CAMP_CREATED           SMALLINT := 0;
    CAMP_SCHEDULED         SMALLINT := 1;
    CAMP_ACTIVE            SMALLINT := 2;
    CAMP_PAUSED            SMALLINT := 4;
    CAMP_RESCHEDULED       SMALLINT := 9;
    CAMP_RETRY_RESCHEDULED SMALLINT := 11;
    CAMP_EXPIRED           SMALLINT := 6;

    -- Schedule Status
    SCH_EXPIRED SMALLINT := 5;

    -- Variables
    var_cnt INTEGER;
    var_camp_id INTEGER;
BEGIN
    -- Check if client is expired and not already inactive
    SELECT COUNT(*)
    INTO var_cnt
    FROM OBD_CLIENT_MAST
    WHERE CLIENT_ID = i_client_id
      AND CLIENT_STATUS != CLIENT_INACTIVE
      AND EXPIRY_DATE <= CURRENT_TIMESTAMP;

    IF var_cnt = 1 THEN
        -- Mark expiry flag
        o_expiry_flg := 1;

        -- Update client status
        UPDATE OBD_CLIENT_MAST
        SET CLIENT_STATUS = CLIENT_INACTIVE
        WHERE CLIENT_ID = i_client_id;

        -- Expire related campaigns
        UPDATE OBD_CAMPAIGN_MAST
        SET CAMP_STATUS = CAMP_EXPIRED
        WHERE CLIENT_ID = i_client_id
          AND CAMP_STATUS IN (
              CAMP_CREATED,
              CAMP_SCHEDULED,
              CAMP_ACTIVE,
              CAMP_PAUSED,
              CAMP_RESCHEDULED,
              CAMP_RETRY_RESCHEDULED
          );

        -- Expire related schedules
        FOR var_camp_id IN
            SELECT CAMP_ID
            FROM OBD_CAMPAIGN_MAST
            WHERE CLIENT_ID = i_client_id
        LOOP
            UPDATE OBD_SCHEDULE
            SET SCHEDULE_STATUS = SCH_EXPIRED
            WHERE CAMP_ID = var_camp_id;
        END LOOP;

        COMMIT;
    ELSE
        o_expiry_flg := 0;
    END IF;
END;
$procedure$
;


-- DROP PROCEDURE obd_blacklist_evr(numeric, varchar, numeric, numeric);

CREATE OR REPLACE PROCEDURE obd_blacklist_evr(IN i_campid numeric, IN i_caller_id character varying, IN i_client_id numeric, IN i_list_id numeric)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_table TEXT;
    lDate TEXT;
    sqlquery TEXT;
 table_exists BOOLEAN;
    -- Constants equivalent to MySQL SET @var = value
    EVT_OBD_SCHEDULE CONSTANT INTEGER := 51;
    RSN_OBD_SCHLD_SYSTEM_BL CONSTANT INTEGER := 206;
    RSN_OBD_SCHLD_CLIENT_BL CONSTANT INTEGER := 212;
BEGIN
    -- Step 1: Set lDate as DDMM
    SELECT TO_CHAR(CURRENT_DATE, 'DDMM') INTO lDate;

    -- Step 2: Construct dynamic table name
  --  var_table := 'ivr_evr_details_' || lDate;

    -- Step 3: Call dependency procedure
 --   CALL obd_camp_evr_proc();

var_table := 'ivr_evr_details_' || TO_CHAR(CURRENT_DATE, 'DDMM');

    SELECT EXISTS (
        SELECT FROM information_schema.tables
        WHERE table_name = var_table
    ) INTO table_exists;

    -- If table doesn't exist, create it
    IF NOT table_exists THEN
        EXECUTE format('
            CREATE TABLE %I (
                evr_event int4 NULL,
                evr_cause int4 NULL,
                evr_reason int4 NULL,
                ref_id int8 NULL,
                short_code varchar(20) NULL,
                request_mode int8 NULL,
                call_ref_num varchar(20) NOT NULL,
                cld_num varchar(20) NULL,
                clg_num varchar(20) NULL,
                content_id int8 NULL,
                content varchar(100) NULL,
                duration int8 NULL,
                charge_unit int4 NULL,
                charge int8 NULL,
                gen_time date NULL,
                schedule_id int8 NULL,
                camp_id int8 NULL
            )', var_table);
    END IF;
    -- Step 4: Build & execute dynamic SQL for SYSTEM_GLOBAL_BL (client_id = 0)
    sqlquery := format($f$
        INSERT INTO %I (
            EVR_EVENT, EVR_CAUSE, EVR_REASON, REF_ID, SHORT_CODE,
            REQUEST_MODE, CALL_REF_NUM, CLD_NUM, CLG_NUM, CONTENT,
            DURATION, CHARGE, GEN_TIME, SCHEDULE_ID, CAMP_ID
        )
        SELECT
            %s, 52, %s, %s, %L, 3, %L,
            d.dest_number, %L, '', 0, 0,
            CURRENT_TIMESTAMP, 0, %s
        FROM obd_dl_details d
        LEFT JOIN (
            SELECT * FROM obd_bl_mast
            WHERE client_id = 0
        ) b ON d.dest_number LIKE b.dest_num || '%%'
        WHERE d.dl_id = %s AND b.dest_num IS NOT NULL;
    $f$,
        var_table,
        EVT_OBD_SCHEDULE,
        RSN_OBD_SCHLD_SYSTEM_BL,
        i_campid,
        i_caller_id,
        concat(i_client_id, '-', i_campid, '-', 0),
        i_caller_id,
        i_campid,
        i_list_id
    );

    EXECUTE sqlquery;

    -- Step 5: Build & execute dynamic SQL for CLIENT_BL
    sqlquery := format($f$
        INSERT INTO %I (
            EVR_EVENT, EVR_CAUSE, EVR_REASON, REF_ID, SHORT_CODE,
            REQUEST_MODE, CALL_REF_NUM, CLD_NUM, CLG_NUM, CONTENT,
            DURATION, CHARGE, GEN_TIME, SCHEDULE_ID, CAMP_ID
        )
        SELECT
            %s, 52, %s, %s, %L, 3, %L,
            d.dest_number, %L, '', 0, 0,
            CURRENT_TIMESTAMP, 0, %s
        FROM obd_dl_details d
        LEFT JOIN (
            SELECT * FROM obd_bl_mast
            WHERE client_id = %s
        ) b ON d.dest_number LIKE b.dest_num || '%%'
        WHERE d.dl_id = %s AND b.dest_num IS NOT NULL;
    $f$,
        var_table,
        EVT_OBD_SCHEDULE,
        RSN_OBD_SCHLD_CLIENT_BL,
        i_campid,
        i_caller_id,
        concat(i_client_id, '-', i_campid, '-', 0),
        i_caller_id,
        i_campid,
        i_client_id,
        i_list_id
    );

    EXECUTE sqlquery;



EXCEPTION WHEN OTHERS THEN
    RAISE NOTICE 'Error Occurred in Procedure OBD_BLACKLIST_EVR: %', SQLERRM;
END;
$procedure$
;



-- DROP PROCEDURE obd_check_holiday_proc(in timestamp, in int2, in int2, in int2, out timestamp);

CREATE OR REPLACE PROCEDURE obd_check_holiday_proc(IN i_date timestamp without time zone, IN i_client_id smallint, IN i_campid smallint, IN i_holiday_flg smallint, OUT o_date timestamp without time zone)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    OBD_MAX_SCHEDULING_DAYS CONSTANT SMALLINT := 15;
    var_cnt        SMALLINT := 0;
    var_date       TIMESTAMP := i_date;
    var_check_date TIMESTAMP := NULL;
    var_end_time   TIMESTAMP := NULL;
BEGIN
    o_date := NULL;

    IF i_holiday_flg = 1 THEN

        WHILE o_date IS NULL AND var_cnt <= OBD_MAX_SCHEDULING_DAYS LOOP
            var_check_date := var_date;
            var_date := NULL;
            SELECT a.holiday_date
            INTO var_date
            FROM holiday_mast a
            JOIN holiday_details b ON a.holiday_id = b.holiday_id
            JOIN obd_campaign_mast c ON b.client_id = c.client_id
            WHERE DATE(a.holiday_date) = DATE(var_check_date)
              AND b.client_id = i_client_id
              AND c.camp_id = i_campid
              AND DATE(var_check_date) <= DATE(c.end_time)
            LIMIT 1;
            IF var_date IS NULL THEN
                SELECT end_time INTO var_end_time
                FROM obd_campaign_mast
                WHERE camp_id = i_campid;

                o_date := var_check_date;
            ELSE
                SELECT end_time INTO var_end_time
                FROM obd_campaign_mast
                WHERE camp_id = i_campid;
                IF DATE(var_date) = DATE(var_end_time) AND DATE(var_date) = CURRENT_DATE THEN
                    o_date := NULL;
                    RETURN;
                END IF;

                var_date := var_date + INTERVAL '1 day';
                var_cnt := var_cnt + 1;
            END IF;
        END LOOP;
    ELSE
        o_date := i_date;
    END IF;
END;
$procedure$
;


-- DROP PROCEDURE obd_client_add_quota(int2, int2, varchar);

CREATE OR REPLACE PROCEDURE obd_client_add_quota(IN i_client_id smallint, IN i_quota smallint, IN i_alert_flg character varying)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_camp smallint;
BEGIN
    CALL obd_quota_reset_interval();


    UPDATE obd_client_mast
       SET alert_flag = i_alert_flg,
           add_to_current_quota = 0
     WHERE client_id = i_client_id;

    FOR var_camp IN
        SELECT DISTINCT b.camp_id
        FROM obd_schedule a
        JOIN obd_campaign_mast b ON a.camp_id = b.camp_id
        WHERE b.client_id = i_client_id
    LOOP
        UPDATE obd_campaign_mast
           SET camp_quota = camp_quota + i_quota
         WHERE camp_id = var_camp;
    END LOOP;

END;
$procedure$
;


-- DROP PROCEDURE obd_client_quota_reset(in int2, in int2, in varchar, out int2);

CREATE OR REPLACE PROCEDURE obd_client_quota_reset(IN i_client_id smallint, IN i_reset_interval smallint, IN i_alert_flg character varying, OUT o_quota smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_flg              VARCHAR(20) DEFAULT '';
    var_tmp              VARCHAR(20) DEFAULT '';
    var_client_quota     SMALLINT DEFAULT 0;
    var_camp             SMALLINT;
    indx                 INTEGER := 0;

    get_camp CURSOR FOR
        SELECT a.camp_id
        FROM obd_schedule a
        JOIN obd_campaign_mast b ON a.camp_id = b.camp_id;

    QUOTA_DAILY   CONSTANT SMALLINT := 1;
    QUOTA_WEEKLY  CONSTANT SMALLINT := 4;
    QUOTA_MONTHLY CONSTANT SMALLINT := 5;
BEGIN
    o_quota := 0;

    CALL obd_quota_reset_interval();

    SELECT allocated_quota INTO var_client_quota
    FROM obd_client_mast
    WHERE client_id = i_client_id;

    IF i_reset_interval = QUOTA_DAILY THEN
        IF EXTRACT(HOUR FROM CURRENT_TIMESTAMP) = 0 AND SUBSTRING(i_alert_flg, 8, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            var_flg := var_tmp || '1' || SUBSTRING(i_alert_flg, 9);

            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;

            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 9);

            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
        END IF;
    END IF;

    IF i_reset_interval = QUOTA_WEEKLY THEN
        IF EXTRACT(DOW FROM CURRENT_DATE) = 0 AND SUBSTRING(i_alert_flg, 9, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            var_flg := var_tmp || '1' || SUBSTRING(i_alert_flg, 10);

            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;

            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 10);

            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
        END IF;
    END IF;

    IF i_reset_interval = QUOTA_MONTHLY THEN
        IF EXTRACT(DAY FROM CURRENT_DATE) = 1 AND SUBSTRING(i_alert_flg, 10, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            var_flg := var_tmp || '1';

            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;

            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 11);

            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
        END IF;
    END IF;

    IF o_quota = 1 THEN
        OPEN get_camp;

        LOOP
            FETCH get_camp INTO var_camp;
            EXIT WHEN NOT FOUND;

            UPDATE obd_campaign_mast
            SET camp_quota = camp_quota + var_client_quota
            WHERE camp_id = var_camp;
        END LOOP;

        CLOSE get_camp;
    END IF;
END;
$procedure$
;

-- DROP PROCEDURE obd_client_quota_reset(in int4, in int4, in varchar, out int4);

CREATE OR REPLACE PROCEDURE obd_client_quota_reset(IN i_client_id integer, IN i_reset_interval integer, IN i_alert_flg character varying, OUT o_quota integer)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_flg              VARCHAR(20) DEFAULT '';
    var_tmp              VARCHAR(20) DEFAULT '';
    var_client_quota     INTEGER DEFAULT 0;
    var_camp             SMALLINT;
    indx                 INTEGER := 0;


    get_camp CURSOR FOR
        SELECT a.camp_id
        FROM obd_schedule a
        JOIN obd_campaign_mast b ON a.camp_id = b.camp_id;

    QUOTA_DAILY   CONSTANT SMALLINT := 1;
    QUOTA_WEEKLY  CONSTANT SMALLINT := 4;
    QUOTA_MONTHLY CONSTANT SMALLINT := 5;
BEGIN
    o_quota := 0;
RAISE NOTICE 'obd_c ient_quota_reset R3';
    CALL obd_quota_reset_interval();
RAISE NOTICE 'obd_c ient_quota_reset R4';
    SELECT allocated_quota INTO var_client_quota
    FROM obd_client_mast
    WHERE client_id = i_client_id;
RAISE NOTICE 'obd_c ient_quota_reset R5';
    IF i_reset_interval = QUOTA_DAILY THEN
        IF EXTRACT(HOUR FROM CURRENT_TIMESTAMP) = 0 AND SUBSTRING(i_alert_flg, 8, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            var_flg := var_tmp || '1' || SUBSTRING(i_alert_flg, 9);
RAISE NOTICE 'obd_c ient_quota_reset R6';
            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;
RAISE NOTICE 'obd_c ient_quota_reset R7';
            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 9);
RAISE NOTICE 'obd_c ient_quota_reset R8';
            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
        END IF;
    END IF;
RAISE NOTICE 'obd_c ient_quota_reset R9';
    IF i_reset_interval = QUOTA_WEEKLY THEN
        IF EXTRACT(DOW FROM CURRENT_DATE) = 0 AND SUBSTRING(i_alert_flg, 9, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            var_flg := var_tmp || '1' || SUBSTRING(i_alert_flg, 10);
RAISE NOTICE 'obd_c ient_quota_reset R10';
            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;
RAISE NOTICE 'obd_c ient_quota_reset R11';
            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 10);

            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
RAISE NOTICE 'obd_c ient_quota_reset R12';
        END IF;
    END IF;

    IF i_reset_interval = QUOTA_MONTHLY THEN
        IF EXTRACT(DAY FROM CURRENT_DATE) = 1 AND SUBSTRING(i_alert_flg, 10, 1)::INT = 0 THEN
            var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            var_flg := var_tmp || '1';
RAISE NOTICE 'obd_c ient_quota_reset R13';
            UPDATE obd_client_mast
            SET available_quota = allocated_quota,
                alert_flag = var_flg
            WHERE client_id = i_client_id;
RAISE NOTICE 'obd_c ient_quota_reset R4';
            o_quota := 1;
        ELSE
            var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            var_flg := var_tmp || '0' || SUBSTRING(i_alert_flg, 11);
RAISE NOTICE 'obd_c ient_quota_reset R5';
            UPDATE obd_client_mast
            SET alert_flag = var_flg
            WHERE client_id = i_client_id;
        END IF;
    END IF;

    IF o_quota = 1 THEN
        OPEN get_camp;
RAISE NOTICE 'obd_c ient_quota_reset R16';
        LOOP
            FETCH get_camp INTO var_camp;
            EXIT WHEN NOT FOUND;
RAISE NOTICE 'obd_c ient_quota_reset R17';
            UPDATE obd_campaign_mast
            SET camp_quota = camp_quota + var_client_quota
            WHERE camp_id = var_camp;
RAISE NOTICE 'obd_c ient_quota_reset R18';
        END LOOP;

        CLOSE get_camp;
RAISE NOTICE 'obd_c ient_quota_reset R19';
    END IF;
END;
$procedure$
;


-- DROP PROCEDURE obd_generate_evr(int2, int2, int2, int2, varchar, numeric, varchar, varchar, varchar, varchar, numeric, numeric, timestamp, numeric, int2);

CREATE OR REPLACE PROCEDURE obd_generate_evr(IN evr_event smallint, IN evr_cause smallint, IN evr_reason smallint, IN ref_id smallint, IN short_code character varying, IN request_mode numeric, IN call_ref_num character varying, IN cld_num character varying, IN clg_num character varying, IN content character varying, IN duration numeric, IN charge numeric, IN gen_time timestamp without time zone, IN schedule_id numeric, IN camp_id smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_table TEXT;
    sql_query TEXT;
    table_exists BOOLEAN;
BEGIN
    var_table := 'ivr_evr_details_' || TO_CHAR(CURRENT_DATE, 'DDMM');

    SELECT EXISTS (
        SELECT FROM information_schema.tables
        WHERE table_name = var_table
    ) INTO table_exists;

    -- If table doesn't exist, create it
    IF NOT table_exists THEN
        EXECUTE format('
            CREATE TABLE %I (
                evr_event int4 NULL,
                evr_cause int4 NULL,
                evr_reason int4 NULL,
                ref_id int8 NULL,
                short_code varchar(20) NULL,
                request_mode int8 NULL,
                call_ref_num varchar(20) NOT NULL,
                cld_num varchar(20) NULL,
                clg_num varchar(20) NULL,
                content_id int8 NULL,
                content varchar(100) NULL,
                duration int8 NULL,
                charge_unit int4 NULL,
                charge int8 NULL,
                gen_time date NULL,
                schedule_id int8 NULL,
                camp_id int8 NULL
            )', var_table);
    END IF;

    -- Construct SQL insert statement
    sql_query := format(
        'INSERT INTO %I (
            evr_event, evr_cause, evr_reason, ref_id, short_code,
            request_mode, call_ref_num, cld_num, clg_num, content,
            duration, charge, gen_time, schedule_id, camp_id
        ) VALUES (
            %s, %s, %s, %s, %L,
            %s, %L, %L, %L, %L,
            %s, %s, %L, %s, %s
        )',
        var_table,
        evr_event, evr_cause, evr_reason, ref_id, short_code,
        request_mode, call_ref_num, cld_num, clg_num, content,
        duration, charge, gen_time, schedule_id, camp_id
    );

    -- Execute the dynamic SQL
    EXECUTE sql_query;

EXCEPTION WHEN OTHERS THEN
    RAISE NOTICE 'Error Occurred in Procedure OBD_GENERATE_EVR: %', SQLERRM;
END;
$procedure$
;


-- DROP PROCEDURE obd_get_allowed_timeframe_proc(in int2, in int2, in int2, in int2, out timestamp, out timestamp, out int2);

CREATE OR REPLACE PROCEDURE obd_get_allowed_timeframe_proc(IN i_campid smallint, IN i_client_id smallint, IN i_tz_flg smallint, IN i_holiday_flg smallint, OUT o_start_time timestamp without time zone, OUT o_end_time timestamp without time zone, OUT o_status smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
   v_st smallint := 0;
  v_et smallint := 0;
  var_req_time smallint := 0;
  var_rec_cnt smallint := 0;
  var_starttime timestamp := NULL;
  var_date timestamp := NULL;
  v_start_time timestamp := NULL;
  v_end_time timestamp := NULL;
  v_curr_date timestamp := NULL;
  v_nextDay int := 0;
  v_gatf_st int := 0;
  v_gatf_et int := 0;
  v_new_date date := NULL;
  days_left int := 0;
  v_temp int := 0;
  v_valid_st int := 0;
  v_valid_et int := 0;
  v_rend_time timestamp := NULL;
  i_cts timestamp without time zone;
  RSN_OBD_SYS_ERR constant smallint := 224;
  RSN_OBD_SCHLD_HOLIDAY constant smallint := 201;
  RSN_OBD_SCHLD_INVALID_TIMEFRAME constant smallint := 205;


     begin

o_status := RSN_OBD_SYS_ERR;

RAISE NOTICE '';
SELECT VALUE
INTO v_gatf_st
FROM IVR_CONFIG_MAIN
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_END_HOUR';


SELECT VALUE
INTO v_gatf_et
FROM IVR_CONFIG_MAIN
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_START_HOUR';

IF i_tz_flg = 1 THEN

    SELECT END_TIME
    INTO v_end_time
    FROM OBD_CAMPAIGN_MAST
    WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;


    SELECT EXTRACT(HOUR FROM CURRENT_TIMESTAMP)
    INTO var_req_time;


    SELECT
        EXTRACT(HOUR FROM a.STARTTIME)::int,
        EXTRACT(HOUR FROM a.ENDTIME)::int,
        COUNT(a.ENDTIME)
    INTO v_st, v_et, var_rec_cnt
    FROM TIME_ZONE_MAST a
    JOIN TIME_ZONE_DETAILS b ON b.TZNO = a.TZNO
    WHERE
        b.CLIENT_ID = i_client_id AND
        EXTRACT(HOUR FROM a.STARTTIME) <= var_req_time AND
        EXTRACT(HOUR FROM a.ENDTIME) > var_req_time
    GROUP BY a.STARTTIME, a.ENDTIME
    LIMIT 1;

SELECT CURRENT_TIMESTAMP
INTO var_date;

CALL OBD_CHECK_HOLIDAY_PROC(
    var_date,
    i_client_id,
    i_campid,
    i_holiday_flg,
    var_starttime
);

IF var_starttime IS NULL THEN
    o_status := RSN_OBD_SCHLD_HOLIDAY;
 RAISE NOTICE'6 var_starttime %',var_starttime;
    return;
END IF;

o_start_time := var_starttime;


SELECT (o_end_time::date - CURRENT_DATE)
INTO days_left;


SELECT (o_start_time::date + (v_st || ' hour')::interval)
INTO o_start_time;

SELECT (o_start_time::date + (v_et || ' hour')::interval)
INTO o_end_time;

IF v_nextDay > 0 THEN
    var_rec_cnt := 0;
END IF;

IF var_rec_cnt IS NULL OR var_rec_cnt = 0 THEN


        SELECT MIN(EXTRACT(HOUR FROM a.STARTTIME))::int, MIN(EXTRACT(HOUR FROM a.ENDTIME))::int
        INTO v_st, v_et
        FROM TIME_ZONE_MAST a, TIME_ZONE_DETAILS b
        WHERE
            b.CLIENT_ID = i_client_id AND
            b.TZNO = a.TZNO AND
            EXTRACT(HOUR FROM a.STARTTIME) > var_req_time;


        IF v_st IS NOT NULL THEN
            SELECT CURRENT_DATE + (v_st || ' hour')::interval
            INTO var_date;

            CALL OBD_CHECK_HOLIDAY_PROC(
                var_date,
                i_client_id,
                i_campid,
                i_holiday_flg,
                var_starttime
            );

            IF var_starttime IS NULL THEN
                o_status := RSN_OBD_SCHLD_HOLIDAY;
                return;
            END IF;

            o_start_time := var_starttime;

            SELECT (o_start_time::date + (v_st || ' hour')::interval)
            INTO o_start_time;

            SELECT (o_start_time::date + (v_et || ' hour')::interval)
            INTO o_end_time;
ELSE
    SELECT MIN(EXTRACT(HOUR FROM a.STARTTIME))::int, MIN(EXTRACT(HOUR FROM a.ENDTIME))::int
    INTO v_st, v_et
    FROM TIME_ZONE_MAST a, TIME_ZONE_DETAILS b
    WHERE b.CLIENT_ID = i_client_id AND b.TZNO = a.TZNO;
    IF v_st IS NOT NULL THEN
        CALL OBD_CHECK_HOLIDAY_PROC(
            var_date,
            i_client_id,
            i_campid,
            i_holiday_flg,
            var_starttime
        );

        IF var_starttime IS NULL THEN
            o_status := RSN_OBD_SCHLD_HOLIDAY;
      return;
        END IF;

        IF (var_starttime::date = CURRENT_DATE) THEN
            SELECT (CURRENT_DATE + INTERVAL '1 day' + (v_st || ' hour')::interval)
            INTO o_start_time;
        ELSE
            SELECT (var_starttime::date + (v_st || ' hour')::interval)
            INTO o_start_time;
        END IF;

        SELECT (o_start_time::date + (v_et || ' hour')::interval)
        INTO o_end_time;
    ELSE
        o_status := RSN_OBD_SCHLD_INVALID_TIMEFRAME;
    END IF;
END IF;


END IF;

IF v_end_time < o_start_time THEN
    o_status := RSN_OBD_SCHLD_INVALID_TIMEFRAME;
    o_start_time := NULL;
    o_end_time := NULL;
	END IF;
ELSE
    IF v_gatf_st = 0 AND v_gatf_et = 0 THEN
        SELECT CURRENT_TIMESTAMP
        INTO var_date;

        CALL OBD_CHECK_HOLIDAY_PROC(
            var_date,
            i_client_id,
            i_campid,
            i_holiday_flg,
            var_starttime
        );

        IF var_starttime IS NULL THEN
            o_status := RSN_OBD_SCHLD_HOLIDAY;
            return;
        END IF;
SELECT a.HOLIDAY_DATE - INTERVAL '1 second'
INTO o_end_time
FROM HOLIDAY_MAST a,
     HOLIDAY_DETAILS b,
     OBD_CAMPAIGN_MAST c
WHERE DATE(a.HOLIDAY_DATE) > var_starttime::date
  AND b.CLIENT_ID = i_client_id
  AND a.HOLIDAY_ID = b.HOLIDAY_ID
  AND b.CLIENT_ID = c.CLIENT_ID
  AND c.CAMP_ID = i_campid
  AND DATE(a.HOLIDAY_DATE) <= DATE(c.END_TIME)
LIMIT 1;

IF o_end_time IS NULL THEN
    SELECT END_TIME
    INTO o_end_time
    FROM OBD_CAMPAIGN_MAST
    WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
END IF;

o_start_time := var_starttime;
ELSE
    SELECT END_TIME
    INTO o_end_time
    FROM OBD_CAMPAIGN_MAST
    WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

   SELECT (o_end_time::date - CURRENT_DATE)
INTO days_left;

SELECT EXTRACT(HOUR FROM CURRENT_TIMESTAMP)::int, EXTRACT(HOUR FROM o_end_time)::int
INTO v_st, v_et;

-- // ----------------------- BARRING CHECK START HERE -----------------------
CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(
    CURRENT_TIMESTAMP::timestamp without time zone,
    o_end_time,
    v_gatf_et,
    v_gatf_st,
    o_start_time,
    o_end_time,
    o_status
);




IF o_start_time IS NULL THEN
    return;
END IF;

v_start_time := o_start_time;
-- v_end_time := o_end_time;
var_date := o_start_time;
-- // --------------------- END OF BARRING CHECK -------------------

IF var_date IS NOT NULL THEN
    CALL OBD_CHECK_HOLIDAY_PROC(
        var_date,
        i_client_id,
        i_campid,
        i_holiday_flg,
        var_starttime
    );

    IF var_starttime IS NULL THEN
        o_status := RSN_OBD_SCHLD_HOLIDAY;
        return;
    END IF;
END IF;
IF (TO_CHAR(var_starttime, 'HH24:MI:SS')::time = '00:00:00'::time) THEN
    SELECT var_starttime + (o_start_time::time)::interval
    INTO o_start_time;
ELSE
    o_start_time := var_starttime;

END IF;

v_end_time := o_end_time;
o_end_time := NULL;

SELECT a.HOLIDAY_DATE - INTERVAL '1 second'
INTO o_end_time
FROM HOLIDAY_MAST a,
     HOLIDAY_DETAILS b,
     OBD_CAMPAIGN_MAST c
WHERE DATE(a.HOLIDAY_DATE) > var_starttime::date
  AND b.CLIENT_ID = i_client_id
  AND a.HOLIDAY_ID = b.HOLIDAY_ID
  AND b.CLIENT_ID = c.CLIENT_ID
  AND c.CAMP_ID = i_campid
  AND DATE(a.HOLIDAY_DATE) <= DATE(c.END_TIME)
LIMIT 1;

IF o_end_time IS NULL THEN
    IF o_start_time::date > v_end_time::date THEN
        v_start_time := o_start_time::date;
    ELSE
        v_start_time := v_end_time::date;
    END IF;
    SELECT v_start_time + (v_end_time::time)::interval
    INTO o_end_time;
ELSE
    IF o_end_time > v_end_time THEN
        v_start_time := o_start_time::date;

        SELECT v_start_time + (v_end_time::time)::interval
        INTO o_end_time;
    END IF;
END IF;

-- CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(o_start_time, o_end_time, v_gatf_et, v_gatf_st, o_start_time, o_end_time, o_status);
-- IF o_start_time IS NULL THEN
--     LEAVE proce_tf;
-- END IF;

END IF;
END IF;
-- Final NULL check for timeframe validity
IF o_start_time IS NULL OR o_end_time IS NULL THEN
    o_status := RSN_OBD_SCHLD_INVALID_TIMEFRAME;
	o_start_time:='01/01/1900 00:00:00';
	o_end_time:='01/01/1900 00:00:00';
END IF;

END;
$procedure$
;


-- DROP PROCEDURE .obd_get_schedule_time_against_barring(in timestamp, in timestamp, in int4, in int4, inout timestamp, inout timestamp, inout int2);

CREATE OR REPLACE PROCEDURE obd_get_schedule_time_against_barring(IN i_cts timestamp without time zone, IN i_cte timestamp without time zone, IN i_btsh integer, IN i_bteh integer, INOUT o_sts timestamp without time zone, INOUT o_ste timestamp without time zone, INOUT o_status smallint)
 LANGUAGE plpgsql
 SECURITY DEFINER
AS $procedure$
DECLARE
    bts   timestamp without time zone;
    bte   timestamp without time zone;
    ndbts timestamp without time zone;

    RSN_OBD_SYS_ERR                CONSTANT smallint := 224;
    RSN_OBD_SCHLD_EXPIRY           CONSTANT smallint := 202;
    RSN_OBD_SCHLD_INVALID_TIMEFRAME CONSTANT smallint := 205;
BEGIN


    o_status := RSN_OBD_SYS_ERR;

    IF (i_cts >= i_cte) THEN
        o_sts := NULL;
        o_ste := NULL;
        o_status := RSN_OBD_SCHLD_EXPIRY;
        RETURN;
    END IF;

    SELECT (DATE(i_cts)) + (i_btsh || ' hour')::interval INTO bts;

    IF (i_bteh > i_btsh) THEN
        SELECT (DATE(i_cts)) + (i_bteh || ' hour')::interval INTO bte;
    ELSE
        SELECT (DATE(i_cts) + 1) + (i_bteh || ' hour')::interval INTO bte;
    END IF;

    IF (i_cts < bts) THEN
        o_sts := i_cts;
        IF (i_cte < bts) THEN
            o_ste := i_cte;
        ELSE
            o_ste := bts;
        END IF;
    ELSE
        IF (i_cte > bte) THEN
            IF (i_cts > bte) THEN
                o_sts := i_cts;
            ELSE
                o_sts := bte;
            END IF;

            SELECT (CURRENT_DATE + 1) + (i_btsh || ' hour')::interval INTO ndbts;

            IF (ndbts < i_cte) THEN
                o_ste := ndbts;
            ELSE
                o_ste := i_cte;
            END IF;
        ELSE
            o_sts := '01/01/1900 00:00:00';
            o_ste := '01/01/1900 00:00:00';
            o_status := RSN_OBD_SCHLD_INVALID_TIMEFRAME;
        END IF;
    END IF;
END;
$procedure$
;


-- DROP PROCEDURE obd_get_timezone(in int2, in int2, in timestamp, in int2, out timestamp);

CREATE OR REPLACE PROCEDURE obd_get_timezone(IN i_client_id smallint, IN i_list_id smallint, IN i_date timestamp without time zone, IN i_home_tz smallint, OUT o_date timestamp without time zone)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_tz       smallint DEFAULT 0;
    var_home_tz  smallint DEFAULT 0;
    var_min_tz   smallint DEFAULT 0;
    var_max_tz   smallint DEFAULT 0;
BEGIN
    SELECT a.min_time_zone, a.max_time_zone
    INTO var_min_tz, var_max_tz
    FROM obd_dl_mast a
    JOIN obd_dl_details b ON a.dl_id = b.dl_id
    WHERE a.client_id = i_client_id
      AND a.dl_id = i_list_id
      AND a.dl_status = 2;

    o_date := NULL;
    var_home_tz := i_home_tz / 60;
    IF var_home_tz > var_min_tz THEN
        var_tz := var_home_tz - var_min_tz;
    END IF;
    IF var_home_tz < var_max_tz THEN
        var_tz := var_max_tz - var_home_tz;
    END IF;
    o_date := i_date AT TIME ZONE 'UTC';

END;
$procedure$
;

-- DROP PROCEDURE obd_quota_reset_interval();

CREATE OR REPLACE PROCEDURE obd_quota_reset_interval()
 LANGUAGE plpgsql
 SECURITY DEFINER
AS $procedure$
DECLARE
QUOTA_DAILY varchar;
QUOTA_WEEKLY varchar;
QUOTA_MONTHLY varchar;

BEGIN
QUOTA_DAILY         :=  1;
QUOTA_WEEKLY        :=  2;
QUOTA_MONTHLY       :=  3;
-- SET @QUOTA_DAILY_WEEKLY  =  4;
-- SET @QUOTA_DAILY_MONTHLY =  5;
END;
$procedure$
;


-- DROP PROCEDURE obd_resp_status_update_proc(in numeric, in numeric, in numeric, in numeric, in numeric, in varchar, in numeric, in numeric, out numeric);

CREATE OR REPLACE PROCEDURE obd_resp_status_update_proc(IN in_schedule_id numeric, IN in_schedule_status numeric, IN in_error_id numeric, IN in_call_duration numeric, IN in_setup_duration numeric, IN in_dtmf_rcvd character varying, IN in_home_tz numeric, IN in_quota_mod numeric, OUT o_result numeric)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    var_error_id          SMALLINT DEFAULT 0;
    var_success_cnt       SMALLINT DEFAULT 0;
    var_failure_cnt       SMALLINT DEFAULT 0;
    var_camp_id           SMALLINT DEFAULT 0;
    var_num_of_attempts   SMALLINT DEFAULT 0;
    var_client_id         SMALLINT DEFAULT 0;
    var_call_attempts     SMALLINT DEFAULT 0;
    var_tz_no             SMALLINT DEFAULT 0;
    var_valid             SMALLINT DEFAULT 0;
    var_rp_id             SMALLINT DEFAULT 0;
    var_ql_type           SMALLINT DEFAULT 0;
    var_camp_app          SMALLINT DEFAULT 0;
    var_lang_id           SMALLINT DEFAULT 0;
    var_dtmf_cnt          SMALLINT DEFAULT 0;
    v_retry_flag          SMALLINT DEFAULT 0;
    v_retry_support       SMALLINT DEFAULT 0;
    var_attempt           NUMERIC DEFAULT 0;
    var_used_quota        NUMERIC DEFAULT 0;
    var_available_quota   NUMERIC DEFAULT 0;
    var_ch_shd_time       NUMERIC DEFAULT 0;
    var_start_time        TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_end_time          TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
-- start_time        TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
--    end_time          TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
 var_start        TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_end          TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_disp_time         TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_next_start        TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_next_end          TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_new_time          TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
    var_s_code            VARCHAR(50);
    var_keyword           VARCHAR(50);
    var_temp              VARCHAR(50);
    var_col_name          VARCHAR(50);
    var_dial_num          VARCHAR(50);
    Err                   VARCHAR(100);
    query                 VARCHAR(500) DEFAULT NULL;
    sec                   VARCHAR(30) DEFAULT '0';
    var_camp_status       SMALLINT DEFAULT 0;
    var_sch_status        SMALLINT DEFAULT 0;

var_row_count integer :=0;

  ERR_BUSY                          CONSTANT INTEGER := 17; 
    ERR_NO_ANSWERE                    CONSTANT INTEGER := 18; 
    ERR_NO_ANSWERE1                   CONSTANT INTEGER := 19;
    ERR_NOT_REACHABLE                 CONSTANT INTEGER := 20;
    ERR_SWITCHED_OFF                  CONSTANT INTEGER := 21; 
    ERR_SWITCHED_OFF1                 CONSTANT INTEGER := 27; 
    ERR_CHANNEL_NOT_AVAILABLE1        CONSTANT INTEGER := 34;
    ERR_CHANNEL_NOT_AVAILABLE2        CONSTANT INTEGER := 41;
    ERR_CHANNEL_NOT_AVAILABLE3        CONSTANT INTEGER := 44;


CAMP_CREATED          CONSTANT INTEGER := 0;
CAMP_SCHEDULED         CONSTANT INTEGER := 1;
CAMP_ACTIVE            CONSTANT INTEGER := 2;
CAMP_INACTIVE          CONSTANT INTEGER := 3;
CAMP_PAUSED            CONSTANT INTEGER := 4;
CAMP_COMPLETED         CONSTANT INTEGER := 5;
CAMP_EXPIRED           CONSTANT INTEGER := 6;
CAMP_ARCHIVED          CONSTANT INTEGER := 7;
CAMP_DELETED           CONSTANT INTEGER := 8;
CAMP_RESCHEDULED       CONSTANT INTEGER := 9;
CAMP_STOPPED           CONSTANT INTEGER := 10;
CAMP_RETRY_RESCHEDULED CONSTANT INTEGER := 11;


    SCH_SCHEDULED                     CONSTANT INTEGER := 0;
    SCH_INPROGRESS                    CONSTANT INTEGER := 1;
    SCH_COMPLETED                     CONSTANT INTEGER := 2;
    SCH_STOPPED                       CONSTANT INTEGER := 3;
    SCH_PAUSED                        CONSTANT INTEGER := 4;
    SCH_EXPIRED                       CONSTANT INTEGER := 5;

QL3 									CONSTANT INTEGER := 4;
    GGI_INTERFACE_GUI                 CONSTANT INTEGER := 1;
    GGI_ADDR_INTERNATIONAL            CONSTANT INTEGER := 1;
    GGI_PLAN_ISDN                     CONSTANT INTEGER := 1;
    GGI_INSTANCE_ID                   CONSTANT INTEGER := 1;
    GGI_INTERFACE_IVR                 CONSTANT INTEGER := 4;
    GGI_INTERFACE_SMS                 CONSTANT INTEGER := 2;
    RSN_OBD_RSP_SMS_SENT              CONSTANT INTEGER := 250;
    GGI_APP_ID                        CONSTANT INTEGER := 0;
    RSN_OBD_RSP_CHANNEL_NOT_AVAILABLE CONSTANT INTEGER := 252;
    RSN_OBD_RSP_NO_ANSWER             CONSTANT INTEGER := 243;
    RSN_OBD_RSP_NO_REACH              CONSTANT INTEGER := 241;
    RSN_OBD_RSP_BUSY                  CONSTANT INTEGER := 244;
    RSN_OBD_RSP_SWITCH_OFF            CONSTANT INTEGER := 242;
    RSN_OBD_RSP_OTHERS                CONSTANT INTEGER := 251;

	BEGIN
 sec := TO_CHAR(NOW(), 'HH24MISS');
RAISE NOTICE 'RESP R1';

  SELECT a.CAMP_ID, a.CALL_ATTEMPTS, a.START_TIME, a.END_TIME, a.DISPATCH_TIME, a.DIAL_NUMBER,
         b.USED_QUOTA, b.SUCCESS_COUNT, b.FAILURE_COUNT, b.CAMP_TYPE, b.CAMP_APPL_ID,
         c.AVAILABLE_QUOTA, c.CLIENT_ID, d.NUM_OF_ATTEMPTS, d.RETRY_POLICY_ID, b.CAMP_STATUS
  INTO var_camp_id, var_call_attempts, var_start_time, var_end_time, var_disp_time, var_dial_num,
       var_used_quota, var_success_cnt, var_failure_cnt, var_ql_type, var_camp_app,
       var_available_quota, var_client_id, var_num_of_attempts, var_rp_id, var_camp_status
  FROM OBD_SCHEDULE a
  JOIN OBD_CAMPAIGN_MAST b ON a.CAMP_ID = b.CAMP_ID
  JOIN OBD_CLIENT_MAST c ON b.CLIENT_ID = c.CLIENT_ID
  JOIN OBD_RETRY_POLICY d ON b.RETRY_POLICY_ID = d.RETRY_POLICY_ID
  WHERE a.SCHEDULE_ID = in_schedule_id;

RAISE NOTICE 'RESP R2';

  IF in_error_id = ERR_CHANNEL_NOT_AVAILABLE1 OR
   in_error_id = ERR_CHANNEL_NOT_AVAILABLE2 OR
   in_error_id = ERR_CHANNEL_NOT_AVAILABLE3 THEN
RAISE NOTICE 'obd_resp_status_update_proc coming here var_call_attempts % ',var_call_attempts;
RAISE NOTICE 'RESP R3';
    IF var_call_attempts = 0 THEN
      UPDATE OBD_CAMPAIGN_MAST
      SET FIRST_ATTEMPT_COUNT = FIRST_ATTEMPT_COUNT - 1,
          CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
      WHERE CAMP_ID = var_camp_id;
RAISE NOTICE 'RESP R4';
    ELSE
      UPDATE OBD_CAMPAIGN_MAST
      SET CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
      WHERE CAMP_ID = var_camp_id;
    END IF;
    SELECT VALUE::NUMERIC INTO var_ch_shd_time
    FROM IVR_CONFIG_MAIN
    WHERE CONFIG_KEY = 'SYS_OBD_CHANNEL_NOT_AVAIL_SCH_TIME';
RAISE NOTICE 'RESP R5';
    var_new_time := NOW() + (var_ch_shd_time || ' minutes')::INTERVAL;
RAISE NOTICE ' Resp1 var_new_time %',var_new_time;
RAISE NOTICE 'RESP R6';
    CALL GET_NEXT_TF(var_client_id, var_camp_id, var_new_time, var_next_start, var_next_end, var_valid);
RAISE NOTICE ' Resp1 var_valid %',var_valid;
    IF var_valid = 1 THEN
      IF var_camp_status = CAMP_PAUSED THEN
        var_sch_status := SCH_PAUSED;
      ELSIF var_camp_status = CAMP_STOPPED THEN
        var_sch_status := SCH_STOPPED;
      ELSE
        var_sch_status := SCH_SCHEDULED;
      END IF;
RAISE NOTICE 'RESP R7';
      UPDATE OBD_SCHEDULE
      SET SCHEDULE_STATUS = var_sch_status,
          START_TIME = var_next_start,
          END_TIME = var_next_end
      WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R8';
    ELSE
      UPDATE OBD_SCHEDULE
      SET SCHEDULE_STATUS = SCH_EXPIRED
      WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R9';
    END IF;
    o_result := RSN_OBD_RSP_CHANNEL_NOT_AVAILABLE;
     CALL  RESCHEDULE_CAMP(var_camp_id, var_client_id, 0);
RAISE NOTICE 'RESP R10';
return;
  END IF;
var_call_attempts := var_call_attempts + 1;
SELECT a.RETRY_POLICY_ID, b.RETRY_POLICY_FLAG
INTO v_retry_support, v_retry_flag
FROM OBD_CAMPAIGN_MAST a, OBD_CLIENT_MAST b
WHERE a.CAMP_ID = var_camp_id AND a.CLIENT_ID = b.CLIENT_ID;
RAISE NOTICE ' Resp1 SCH_STOPPED   in_error_id %',in_error_id;
IF in_schedule_status = SCH_STOPPED THEN
   CASE in_error_id
      WHEN ERR_NO_ANSWERE THEN
         var_error_id := RSN_OBD_RSP_NO_ANSWER;
         var_col_name := 'NO_ANSWER_AT';

      WHEN ERR_NO_ANSWERE1 THEN
         var_error_id := RSN_OBD_RSP_NO_ANSWER;
         var_col_name := 'NO_ANSWER_AT';

      WHEN ERR_NOT_REACHABLE THEN
         var_error_id := RSN_OBD_RSP_NO_REACH;
         var_col_name := 'NOT_REACH_AT';

      WHEN ERR_SWITCHED_OFF1 THEN
         var_error_id := RSN_OBD_RSP_SWITCH_OFF;
         var_col_name := 'SWITCH_OFF_AT';

      WHEN ERR_BUSY THEN
         var_error_id := RSN_OBD_RSP_BUSY;
         var_col_name := 'SUBS_BUSY_AT';

      WHEN ERR_SWITCHED_OFF THEN
         var_error_id := RSN_OBD_RSP_SWITCH_OFF;
         var_col_name := 'SWITCH_OFF_AT';

      ELSE
         var_error_id := RSN_OBD_RSP_OTHERS;
         var_col_name := NULL;
   END CASE;
END IF;
RAISE NOTICE 'RESP R11';


IF in_schedule_status = SCH_COMPLETED THEN
RAISE NOTICE 'RESP R12';
    UPDATE OBD_CAMPAIGN_MAST
    SET SUCCESS_COUNT = SUCCESS_COUNT + 1,
        USED_QUOTA = USED_QUOTA + in_quota_mod,
        CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
    WHERE CAMP_ID = var_camp_id;
RAISE NOTICE 'RESP R13';

    UPDATE OBD_CLIENT_MAST
    SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
    WHERE CLIENT_ID = var_client_id;
RAISE NOTICE 'RESP R14';
    UPDATE OBD_SCHEDULE
    SET SCHEDULE_STATUS = SCH_COMPLETED,
        ERROR_ID = var_error_id,
        CALL_DURATION = in_call_duration,
        SETUP_DURATION = in_setup_duration,
        CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
        DTMF_RCVD = in_dtmf_rcvd
    WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R15';
o_result := 1;

RAISE NOTICE 'RESP R16';
    INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
        SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
    VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
        var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);
    IF var_ql_type = QL3 AND in_dtmf_rcvd IS NOT NULL THEN
RAISE NOTICE 'RESP R17';
        SELECT a.SHORT_CODE, a.KEYWORD, b.LANGUAGE_ID, COUNT(*)
        INTO var_s_code, var_keyword, var_lang_id, var_dtmf_cnt
        FROM OBD_QL_TYPE3_DETAILS a, OBD_QL_TYPE3_MAST b
        WHERE a.QL_APP_ID = b.QL_APP_ID AND a.QL_APP_ID = var_camp_app AND a.DTMF = in_dtmf_rcvd;
        IF var_lang_id = 1 THEN
RAISE NOTICE 'RESP R18';
            var_lang_id := 0;
        END IF;
        IF var_dtmf_cnt IS NOT NULL AND var_dtmf_cnt != 0 THEN
RAISE NOTICE 'RESP R19';
--            INSERT INTO ivrggi.GGI_GENERIC_MESSAGE (record_id, event_no, gen_data, gen_data_index, orig_addr,
--                orig_addtype, orig_numplan, dest_addr, dest_numplan, dest_addtype, language_id,
--                app_id, schd_del_time, req_entity, instance_id)
--            VALUES (in_schedule_id, RSN_OBD_RSP_SMS_SENT, var_keyword, length(var_keyword), var_dial_num,
--                GGI_ADDR_INTERNATIONAL, GGI_PLAN_ISDN, var_s_code, GGI_PLAN_ISDN, GGI_ADDR_INTERNATIONAL, var_lang_id,
--                GGI_APP_ID, CURRENT_TIMESTAMP, GGI_INTERFACE_SMS, GGI_INSTANCE_ID);
        END IF;
    END IF;
END IF;

IF in_schedule_status = SCH_STOPPED THEN
RAISE NOTICE ' Resp1 SCH_STOPPED   v_retry_flag % var_col_name %  v_retry_support %',v_retry_flag,var_col_name,v_retry_support;
    IF v_retry_flag = 0 OR v_retry_support = -1 OR var_col_name IS NULL THEN
RAISE NOTICE 'RESP R19';
        UPDATE OBD_CAMPAIGN_MAST
        SET FAILURE_COUNT = FAILURE_COUNT + 1,
            USED_QUOTA = USED_QUOTA + in_quota_mod,
            CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
        WHERE CAMP_ID = var_camp_id;
    --    COMMIT;
RAISE NOTICE 'RESP R20';
        UPDATE OBD_CLIENT_MAST
        SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
        WHERE CLIENT_ID = var_client_id;
RAISE NOTICE 'RESP R21';
  --      COMMIT;
        UPDATE OBD_SCHEDULE
        SET SCHEDULE_STATUS = SCH_STOPPED,
            ERROR_ID = var_error_id,
            CALL_DURATION = in_call_duration,
            SETUP_DURATION = in_setup_duration,
            CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
            DTMF_RCVD = in_dtmf_rcvd
        WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R22';
        o_result := 1;
        INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
            SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
        VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
            var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);
RAISE NOTICE 'RESP R23';
    ELSE
        IF (var_num_of_attempts + 1) > var_call_attempts THEN
            CALL COL_SEL_PROC(var_col_name, var_call_attempts, var_rp_id, var_attempt);
RAISE NOTICE 'RESP R24';
RAISE NOTICE ' Resp1 SCH_STOPPED   var_attempt % var_rp_id %  var_call_attempts % var_col_name %',var_attempt,var_rp_id,var_call_attempts,var_col_name;

            var_new_time := CURRENT_TIMESTAMP + (var_attempt || ' minutes')::interval;
RAISE NOTICE ' Resp1 var_new_time %',var_new_time;
            CALL GET_NEXT_TF(var_client_id, var_camp_id, var_new_time, var_start, var_end, var_valid);
            INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
                SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
            VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
                var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);
RAISE NOTICE 'RESP R24 -1';
            IF var_valid = 1 THEN
RAISE NOTICE ' Resp1 var_valid %',var_valid;
                UPDATE OBD_CAMPAIGN_MAST
                SET USED_QUOTA = USED_QUOTA + in_quota_mod,
                    CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
                WHERE CAMP_ID = var_camp_id;
             --   COMMIT;
RAISE NOTICE 'RESP R25';
                UPDATE OBD_CLIENT_MAST
                SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
                WHERE CLIENT_ID = var_client_id;
       --         COMMIT;
RAISE NOTICE 'RESP R26';
                IF var_camp_status = CAMP_PAUSED THEN
                    var_sch_status := SCH_PAUSED;
                ELSIF var_camp_status = CAMP_STOPPED THEN
                    var_sch_status := SCH_STOPPED;
                ELSE
                    var_sch_status := SCH_SCHEDULED;
                END IF;
RAISE NOTICE 'RESP R27';
                UPDATE OBD_SCHEDULE
                SET SCHEDULE_STATUS = var_sch_status,
                    ERROR_ID = var_error_id,
                    START_TIME = var_start,
                    END_TIME = var_end,
                    CALL_DURATION = in_call_duration,
                    SETUP_DURATION = in_setup_duration,
                    CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
                    DTMF_RCVD = in_dtmf_rcvd
                WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R28';
            ELSIF var_valid = 0 THEN
                UPDATE OBD_SCHEDULE
                SET SCHEDULE_STATUS = SCH_STOPPED,
                    ERROR_ID = var_error_id,
                    CALL_DURATION = in_call_duration,
                    SETUP_DURATION = in_setup_duration,
                    CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
                    DTMF_RCVD = in_dtmf_rcvd
                WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R29';
                UPDATE OBD_CAMPAIGN_MAST
                SET FAILURE_COUNT = FAILURE_COUNT + 1,
                    USED_QUOTA = USED_QUOTA + in_quota_mod,
                    CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
                WHERE CAMP_ID = var_camp_id;
RAISE NOTICE 'RESP R30';
             --   COMMIT;
                UPDATE OBD_CLIENT_MAST
                SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
                WHERE CLIENT_ID = var_client_id;
RAISE NOTICE 'RESP R31';
           --     COMMIT;
            END IF;
        END IF;
        IF (var_num_of_attempts + 1) = var_call_attempts THEN
            INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
                SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
            VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
                var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);
RAISE NOTICE 'RESP R32';
            UPDATE OBD_SCHEDULE
            SET SCHEDULE_STATUS = SCH_STOPPED,
                ERROR_ID = var_error_id,
                CALL_DURATION = in_call_duration,
                SETUP_DURATION = in_setup_duration,
                CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
                DTMF_RCVD = in_dtmf_rcvd
            WHERE SCHEDULE_ID = in_schedule_id;
RAISE NOTICE 'RESP R33';
            UPDATE OBD_CAMPAIGN_MAST
            SET FAILURE_COUNT = FAILURE_COUNT + 1,
                USED_QUOTA = USED_QUOTA + in_quota_mod,
                CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
            WHERE CAMP_ID = var_camp_id;
RAISE NOTICE 'RESP R34';
          --  COMMIT;
            UPDATE OBD_CLIENT_MAST
            SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
            WHERE CLIENT_ID = var_client_id;
     --       COMMIT;
RAISE NOTICE 'RESP R35';
        END IF;
    END IF;
END IF;

--COMMIT;


o_result := 1;
CALL  RESCHEDULE_CAMP(var_camp_id, var_client_id, 0);
RAISE NOTICE 'RESP R36';
o_result := 1;

EXCEPTION WHEN OTHERS THEN
   o_result := 0;
PERFORM o_result;
 RAISE NOTICE 'Error: %', SQLERRM;
RAISE NOTICE 'Error Occurred in Procedure OBD_RSP_STATUS_UPDATE_PROC';
	END;
$procedure$
;



-- DROP PROCEDURE tts_plc_hldr_sub(int4, int4, int2, timestamp, timestamp);

CREATE OR REPLACE PROCEDURE tts_plc_hldr_sub(IN i_client_id integer, IN i_campid integer, IN i_list_id smallint, IN i_launch_time timestamp without time zone, IN i_end_time timestamp without time zone)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
schedule_row RECORD;
    var_param1_key varchar := NULL;
    var_param2_key varchar := NULL;
    var_param3_key varchar := NULL;
    var_param4_key varchar := NULL;
    var_param5_key varchar := NULL;
    var_tts_msg    varchar := NULL;
BEGIN
    RAISE NOTICE 'coming to tts';

 RAISE NOTICE '=== STARTING TTS PROCEDURE ===';
    RAISE NOTICE 'Input: client_id=%, camp_id=%, list_id=%, launch_time=%, end_time=%',
        i_client_id, i_campid, i_list_id, i_launch_time, i_end_time;


    SELECT tts_msg
    INTO var_tts_msg
    FROM obd_campaign_mast
    WHERE camp_id = i_campid;

    RAISE NOTICE 'Fetched TTS message: %', var_tts_msg;


    SELECT param1_key, param2_key, param3_key, param4_key, param5_key
    INTO var_param1_key, var_param2_key, var_param3_key, var_param4_key, var_param5_key
    FROM obd_dl_mast
    WHERE dl_id = i_list_id;

RAISE NOTICE 'Keys: %, %, %, %, %',
    var_param1_key, var_param2_key, var_param3_key, var_param4_key, var_param5_key;

    RAISE NOTICE 'Fetched param keys: %, %, %, %, %',
        var_param1_key, var_param2_key, var_param3_key, var_param4_key, var_param5_key;


 INSERT INTO obd_schedule (
    camp_id,
    schedule_mode,
    start_time,
    end_time,
    dispatch_time,
    call_attempts,
    caller_id,
    dial_number,
    param_6,
    param_1,
    param_2,
    param_3,
    param_4,
    param_5,
    schedule_status,
    error_id,
    call_duration,
    setup_duration,
    dtmf_rcvd,
    device_status
--tts_enabled
)
SELECT
    camp_id,
    0,
    i_launch_time,
    i_end_time,
    NULL,
    0,
    caller_id,
dl_details.dest_number,
       replace(
        replace(
            replace(
                replace(
                    replace(
                        obd_campaign_mast.tts_msg,
                        '__$1__', coalesce(dl_details.dl_param1,'')
                    ),
                    '__$2__', coalesce(dl_details.dl_param2,'')
                ),
                '__$3__', coalesce(dl_details.dl_param3,'')
            ),
            '__$4__', coalesce(dl_details.dl_param4,'')
        ),
        '__$5__', coalesce(dl_details.dl_param5,'')
    ) AS param_1,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    0,
    0,
    0,
    0,
    NULL,
    0
FROM obd_campaign_mast,
     (
         SELECT obd_dl_details.*
         FROM obd_dl_details
         LEFT JOIN (
             SELECT * FROM obd_bl_mast
             WHERE client_id = 0 OR client_id = i_client_id
         ) AS b
         ON obd_dl_details.dest_number LIKE b.dest_num || '%'
         WHERE obd_dl_details.dl_id = i_list_id
           AND b.dest_num IS NULL
     ) AS dl_details
WHERE obd_campaign_mast.camp_id = i_campid
  AND dl_details.dl_id = obd_campaign_mast.list_id;

-- After your INSERT ... SELECT
FOR schedule_row IN
    SELECT *
    FROM obd_schedule
    WHERE camp_id = i_campid
      AND dial_number IN (
          SELECT dest_number
          FROM obd_dl_details
          WHERE dl_id = i_list_id
      )
LOOP
    RAISE NOTICE 'Inserted row: camp_id=%, dial_number=%, param_1=%, param_2=%, param_3=%, param_4=%, param_5=%',
        schedule_row.camp_id,
        schedule_row.dial_number,
        schedule_row.param_1,
        schedule_row.param_2,
        schedule_row.param_3,
        schedule_row.param_4,
        schedule_row.param_5;
END LOOP;


EXCEPTION
    WHEN OTHERS THEN
        RAISE NOTICE 'SQL Exception: %', SQLERRM;
END;
$procedure$
;

-- DROP PROCEDURE obd_val_and_sch_camp_proc(in int4, in int4, in int4, out int2, out int2, out int2, out int2, out int2, out int8, out int8, out timestamp, out timestamp, out int2, out int2, out int8, out int8, out int2, out varchar);

-- DROP PROCEDURE obd_val_and_sch_camp_proc(in int4, in int4, in int4, out int2, out int2, out int2, out int2, out int2, out int8, out int8, out timestamp, out timestamp, out int2, out int2, out int8, out int8, out int2, out varchar);

CREATE OR REPLACE PROCEDURE obd_val_and_sch_camp_proc(IN i_client_id integer, IN i_campid integer, IN i_home_tz integer, OUT o_scheduler smallint, OUT o_tz_flg smallint, OUT o_gmt_tz_flg smallint, OUT o_holiday_flg smallint, OUT o_list_id smallint, OUT o_rec_cnt bigint, OUT o_bl_cnt bigint, OUT o_launch_time timestamp without time zone, OUT o_end_time timestamp without time zone, OUT o_camp_type smallint, OUT o_camp_status smallint, OUT o_camp_quota bigint, OUT o_used_quota bigint, OUT o_cal_limit smallint, OUT o_caller_id character varying)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    indx               smallint := 0;
    var_start_time     timestamp := NULL;
    var_end_time       timestamp := NULL;
    var_dest_num       varchar := NULL;
    var_progress       smallint := 0;
    var_act_camp_cnt   smallint := 0;
   var_sys_max_paralle_camp INTEGER := 0;
    var_status         smallint DEFAULT 0;
var_dl_type smallint := 0;

i_client_id SMALLINT := i_client_id::SMALLINT;
i_campid    SMALLINT := i_campid::SMALLINT;
i_home_tz   SMALLINT :=i_home_tz::SMALLINT;

    -- Dummy constants (replace with real values)
   RSN_OBD_SYS_ERR constant smallint := 224;
--  RSN_OBD_SCHLD_HOLIDAY constant smallint := 201;
  RSN_OBD_SCHLD_INVALID_TIMEFRAME constant smallint := 205;
    RSN_OBD_SCHLD_EXPIRY          constant smallint := 202;
    RSN_OBD_SCHLD_HOLIDAY         constant smallint := 201;
    CAMP_ACTIVE                   constant smallint := 2;
    CAMP_STOPPED                  constant smallint := 10;
    CAMP_EXPIRED                  constant smallint := 6;
    DL_ACTIVE                     constant smallint := 0;
	RSN_OBD_SCHLD_DL_ACTIVE        constant smallint:=203;
	RSN_OBD_SCHLD_COMPLETE_BL     constant smallint :=211;
	RSN_OBD_RESCHLD_SUCCESS       constant smallint :=209;
	RSN_OBD_SCHLD_SUCCESS         constant smallint :=208;
	RSN_OBD_DSPTCH_SUCCESS         constant smallint :=226;
	RSN_OBD_RETRY_RESCHLD_SUCCESS   constant smallint :=210;
	RSN_OBD_STOPPED               constant smallint :=212; -- Added by rithesh
	CAMP_CREATED					constant smallint :=0;
	CAMP_RESCHEDULED   				constant smallint :=9;
	CAMP_SCHEDULED					constant smallint :=1;
	CAMP_RETRY_RESCHEDULED			constant smallint :=11;
	DL_INUSE						constant smallint :=2;
	SCH_SCHEDULED					constant smallint :=0;
	SCH_STOPPED						constant smallint :=3;	
	CAMP_COMPLETED					constant smallint :=5;
RSN_OBD_SCHLD_CAMP_EXCEEDED constant smallint := 207;

var_schedule_cnt   INT         DEFAULT 0;
    v_endt timestamp;

BEGIN
RAISE NOTICE 'Input - i_client_id: %, i_campid: %, i_home_tz: %', i_client_id, i_campid, i_home_tz;

    --RAISE NOTICE 'Error Occurred in Procedure OBD_VAL_AND_SCH_CAMP_PROC';
RAISE NOTICE 'R1';
    o_scheduler := RSN_OBD_SYS_ERR;
    o_bl_cnt := 0;
RAISE NOTICE 'R2';
    --CALL obd_dl_status_proc();
    --CALL obd_camp_status_proc();
    --CALL obd_camp_type_proc();
    --CALL obd_schedule_mode_proc();
    --CALL obd_schedule_status_proc();
--    CALL obd_camp_evr_proc();

   SELECT value::integer INTO var_sys_max_paralle_camp
FROM ivr_config_main
WHERE config_key = 'SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT';

RAISE NOTICE 'R3';
    SELECT caller_id, list_id, camp_status, camp_type, camp_quota, used_quota, call_limit, end_time
    INTO o_caller_id, o_list_id, o_camp_status, o_camp_type, o_camp_quota, o_used_quota, o_cal_limit, v_endt
    FROM obd_campaign_mast
    WHERE camp_id = i_campid AND client_id = i_client_id;
RAISE NOTICE 'R4';
    SELECT time_zone_flag, gmt_time_zone_flag, holiday_flag, in_progress
    INTO o_tz_flg, o_gmt_tz_flg, o_holiday_flg, var_progress
    FROM obd_client_mast
    WHERE client_id = i_client_id;
RAISE NOTICE 'R5';
    IF var_progress >= var_sys_max_paralle_camp AND o_camp_status != CAMP_ACTIVE THEN
        o_scheduler := RSN_OBD_SCHLD_CAMP_EXCEEDED;
        RETURN;
    END IF;
RAISE NOTICE 'R6';
RAISE NOTICE 'Before timeframe proc: camp_id=%, client_id=%, tz_flg=%, holiday_flg=%',
    i_campid, i_client_id, o_tz_flg, o_holiday_flg;
    CALL obd_get_allowed_timeframe_proc(i_campid, i_client_id, o_tz_flg, o_holiday_flg, var_start_time, var_end_time, o_scheduler);
RAISE NOTICE 'After timeframe proc: start_time=%, end_time=%, scheduler=%',
    var_start_time, var_end_time, o_scheduler;
    IF o_scheduler = RSN_OBD_SCHLD_INVALID_TIMEFRAME THEN
        o_scheduler := o_scheduler;
        UPDATE obd_campaign_mast
        SET camp_status = CAMP_STOPPED,
            launch_time = o_launch_time
        WHERE client_id = i_client_id AND camp_id = i_campid;
        RETURN;
    END IF;
RAISE NOTICE 'R7';
    IF o_scheduler = RSN_OBD_SCHLD_EXPIRY THEN
        o_scheduler := o_scheduler;
        UPDATE obd_campaign_mast
        SET camp_status = CAMP_EXPIRED
        WHERE client_id = i_client_id AND camp_id = i_campid;
RAISE NOTICE 'R8';
        IF o_camp_status = CAMP_ACTIVE THEN
            UPDATE obd_dl_mast
            SET dl_status = DL_ACTIVE
            WHERE dl_id = o_list_id;

            UPDATE obd_client_mast
            SET in_progress = in_progress - 1
            WHERE client_id = i_client_id;
        END IF;

        RETURN;
    END IF;
RAISE NOTICE 'R9';
    IF o_scheduler = RSN_OBD_SCHLD_HOLIDAY THEN
        UPDATE obd_campaign_mast
        SET camp_status = CAMP_STOPPED
        WHERE client_id = i_client_id AND camp_id = i_campid;

        o_scheduler := o_scheduler;
        RETURN;
    END IF;
RAISE NOTICE 'R10';
    IF o_gmt_tz_flg = 1 THEN
        CALL obd_get_timezone(i_client_id, o_list_id, var_start_time, i_home_tz, o_launch_time);
        CALL obd_get_timezone(i_client_id, o_list_id, var_end_time, i_home_tz, o_end_time);
    ELSE
        o_launch_time := var_start_time;
        o_end_time := var_end_time;
    END IF;
RAISE NOTICE 'Value of luanch time % and end time %',o_launch_time,o_end_time;
    IF o_camp_status = CAMP_CREATED THEN

        SELECT dl_status
        INTO var_status
        FROM obd_dl_mast
        WHERE dl_id = o_list_id AND client_id = i_client_id;

        IF var_status = DL_ACTIVE THEN


            SELECT COUNT(*)
            INTO o_rec_cnt
            FROM obd_dl_details
            WHERE dl_id = o_list_id;
 SELECT dl_type
INTO var_dl_type
FROM obd_dl_mast
WHERE dl_id = o_list_id;
RAISE NOTICE '%s dltyp is ',var_dl_type;
IF var_dl_type = 4 THEN
    CALL tts_plc_hldr_sub(i_client_id, i_campid, o_list_id, o_launch_time, o_end_time);
ELSE

            INSERT INTO obd_schedule (
                camp_id,
                schedule_mode,
                start_time,
                end_time,
                dispatch_time,
                call_attempts,
                caller_id,
                dial_number,
                param_1,
                param_2,
                param_3,
                param_4,
                param_5,
                schedule_status,
                error_id,
                call_duration,
                setup_duration,
                dtmf_rcvd,
                device_status
            )
            SELECT
                camp_id,
                0,
                o_launch_time,
                o_end_time,
                NULL,
                0,
                caller_id,
                dl_details.dest_number,
                dl_details.dl_param1,
                dl_details.dl_param2,
                dl_details.dl_param3,
                dl_details.dl_param4,
                dl_details.dl_param5,
                0,
                0,
                0,
                0,
                NULL,
                0
            FROM obd_campaign_mast,
            (
                SELECT obd_dl_details.*
                FROM obd_dl_details
                LEFT JOIN (
                    SELECT * FROM obd_bl_mast
                    WHERE client_id = 0 OR client_id = i_client_id
                ) AS b
                ON obd_dl_details.dest_number LIKE b.dest_num || '%'
                WHERE obd_dl_details.dl_id = o_list_id
                AND b.dest_num IS NULL
            ) AS dl_details
            WHERE obd_campaign_mast.camp_id = i_campid
              AND dl_details.dl_id = obd_campaign_mast.list_id;

--update obd_schedule set tts_enabled =1 where obd_schedule.camp_id = i_campid;  -- Added by rithesh
END IF;
--            COMMIT;

            -- Call Procedure to Generate BlackList EVR
            CALL obd_blacklist_evr(i_campid, o_caller_id, i_client_id, o_list_id);

        ELSE
            o_scheduler := RSN_OBD_SCHLD_DL_ACTIVE;
            RETURN;
        END IF;
           SELECT COUNT(*)
    INTO var_schedule_cnt
    FROM obd_schedule
    WHERE camp_id = i_campid;

    IF var_schedule_cnt = 0 THEN
        UPDATE obd_campaign_mast
        SET camp_status = CAMP_COMPLETED
        WHERE client_id = i_client_id AND camp_id = i_campid;

        o_scheduler := RSN_OBD_SCHLD_COMPLETE_BL;
        RETURN;
    ELSE
        UPDATE obd_campaign_mast
        SET list_rec_count = var_schedule_cnt
        WHERE client_id = i_client_id AND camp_id = i_campid;
    END IF;

    IF o_launch_time > CURRENT_TIMESTAMP THEN
        UPDATE obd_campaign_mast
        SET camp_status = CAMP_RESCHEDULED,
            launch_time = o_launch_time
        WHERE client_id = i_client_id AND camp_id = i_campid;

        o_scheduler := RSN_OBD_RESCHLD_SUCCESS;
    ELSE
        o_scheduler := RSN_OBD_SCHLD_SUCCESS;
    END IF;

END IF;
    IF o_camp_status = CAMP_RESCHEDULED THEN
        UPDATE obd_schedule
        SET start_time = GREATEST(start_time, o_launch_time),
            end_time = o_end_time
        WHERE camp_id = i_campid AND schedule_status = SCH_SCHEDULED;

        IF o_launch_time > CURRENT_TIMESTAMP THEN
            o_scheduler := RSN_OBD_RESCHLD_SUCCESS;
            UPDATE obd_campaign_mast
            SET camp_status = CAMP_RESCHEDULED,
                launch_time = o_launch_time
            WHERE client_id = i_client_id AND camp_id = i_campid;
        ELSE
            o_scheduler := RSN_OBD_DSPTCH_SUCCESS;
        END IF;
    END IF;

    IF o_camp_status = CAMP_ACTIVE THEN
        UPDATE obd_schedule
        SET start_time = GREATEST(start_time, o_launch_time),
            end_time = o_end_time
        WHERE camp_id = i_campid AND schedule_status = SCH_SCHEDULED;

        UPDATE obd_campaign_mast
        SET camp_status = CAMP_RESCHEDULED,
            launch_time = o_launch_time
        WHERE client_id = i_client_id AND camp_id = i_campid;

        o_scheduler := RSN_OBD_RESCHLD_SUCCESS;
    END IF;

    IF o_camp_status = CAMP_RETRY_RESCHEDULED THEN
        o_scheduler := RSN_OBD_RETRY_RESCHLD_SUCCESS;
    END IF;

    IF var_start_time > v_endt THEN
        o_scheduler := RSN_OBD_STOPPED;

        UPDATE obd_campaign_mast
        SET camp_status = CAMP_STOPPED
        WHERE client_id = i_client_id AND camp_id = i_campid;

        UPDATE obd_dl_mast
        SET dl_status = DL_ACTIVE
        WHERE dl_id = o_list_id;

        IF o_camp_status = 2 THEN
            UPDATE obd_client_mast
            SET in_progress = in_progress - 1
            WHERE client_id = i_client_id;
        END IF;

        UPDATE obd_schedule
        SET schedule_status = SCH_STOPPED
        WHERE camp_id = i_campid AND schedule_status = SCH_SCHEDULED;
    END IF;

    IF o_scheduler = RSN_OBD_SCHLD_SUCCESS OR
       o_scheduler = RSN_OBD_DSPTCH_SUCCESS OR
       o_scheduler = RSN_OBD_RETRY_RESCHLD_SUCCESS THEN

        UPDATE obd_campaign_mast
        SET camp_status = CAMP_SCHEDULED
        WHERE client_id = i_client_id AND camp_id = i_campid;

        UPDATE obd_client_mast
        SET in_progress = in_progress + 1
        WHERE client_id = i_client_id;

        UPDATE obd_dl_mast
        SET dl_status = DL_INUSE
        WHERE dl_id = o_list_id;
    END IF;
RAISE NOTICE 'Output - o_scheduler: %, o_tz_flg: %, o_gmt_tz_flg: %, o_holiday_flg: %, o_list_id: %, o_rec_cnt: %, o_bl_cnt: %, o_launch_time: %, o_end_time: %, o_camp_type: %, o_camp_status: %, o_camp_quota: %, o_used_quota: %, o_cal_limit: %, o_caller_id: %',
    o_scheduler, o_tz_flg, o_gmt_tz_flg, o_holiday_flg, o_list_id,
    o_rec_cnt, o_bl_cnt, o_launch_time, o_end_time, o_camp_type, o_camp_status,
    o_camp_quota, o_used_quota, o_cal_limit, o_caller_id;

END;

$procedure$
;



-- DROP PROCEDURE reschedule_camp(int4, int4, int4);

CREATE OR REPLACE PROCEDURE reschedule_camp(IN i_campid integer, IN i_clientid integer, IN i_dispatcher_exit integer)
 LANGUAGE plpgsql
AS $procedure$

DECLARE
    TotalCount INT := 0;
    sec_left   INT := 0;
    att_count  INT := 0;
    scount     INT := 0;
    fcount     INT := 0;
    lcount     INT := 0;
    dcount     INT := 0;
    firstcount INT := 0;
    camp_st    INT := 0;
    rcount     INT := 0;
    listid     INT := 0;
    next_st    TIMESTAMP := NULL;
    update_flg INT := 0;
    dispactive SMALLINT := 1;

    sec TEXT := '';
    seq INT := 0;
BEGIN
    SELECT TO_CHAR(NOW(), 'HH24MISS') INTO sec;
    SELECT LIST_ID, SUCCESS_COUNT, FAILURE_COUNT, LIST_REC_COUNT, DIALLED_COUNT,
           FIRST_ATTEMPT_COUNT, CALLS_IN_PROGRESS, DISP_ACTIVE, CAMP_STATUS
    INTO listid, scount, fcount, lcount, dcount, firstcount, rcount, dispactive, camp_st
    FROM OBD_CAMPAIGN_MAST
    WHERE CLIENT_ID = i_clientid AND CAMP_ID = i_campid;
    IF i_dispatcher_exit = 1 THEN
        IF rcount != 0 OR camp_st != 2 THEN
            RETURN;
        END IF;
    END IF;
    TotalCount := scount + fcount;

    IF TotalCount = lcount THEN
        UPDATE OBD_CAMPAIGN_MAST
        SET CAMP_STATUS = 5
        WHERE CAMP_ID = i_campid;
        UPDATE OBD_DL_MAST
        SET DL_STATUS = 0
        WHERE CLIENT_ID = i_clientid AND DL_ID = listid;
        UPDATE OBD_CLIENT_MAST
        SET IN_PROGRESS = IN_PROGRESS - 1
        WHERE CLIENT_ID = i_clientid;

    ELSE
        att_count := lcount - firstcount;
        IF rcount = 0 AND camp_st != 2 THEN
            update_flg := 1;

            UPDATE OBD_DL_MAST
            SET DL_STATUS = 0
            WHERE CLIENT_ID = i_clientid AND DL_ID = listid;
            UPDATE OBD_CLIENT_MAST
            SET IN_PROGRESS = IN_PROGRESS - 1
            WHERE CLIENT_ID = i_clientid;
            SELECT MIN(START_TIME) INTO next_st
            FROM OBD_SCHEDULE
            WHERE CAMP_ID = i_campid AND START_TIME >= NOW() AND SCHEDULE_STATUS = 0;
        END IF;
        IF (att_count = 0 OR (dispactive = 0 AND camp_st = 2)) AND rcount = 0 THEN
            IF update_flg = 0 THEN
                UPDATE OBD_DL_MAST
                SET DL_STATUS = 0
                WHERE CLIENT_ID = i_clientid AND DL_ID = listid;
                UPDATE OBD_CLIENT_MAST
                SET IN_PROGRESS = IN_PROGRESS - 1
                WHERE CLIENT_ID = i_clientid;
            END IF;
            SELECT MIN(START_TIME) INTO next_st
            FROM OBD_SCHEDULE
            WHERE CAMP_ID = i_campid AND START_TIME >= NOW() AND SCHEDULE_STATUS = 0;
            UPDATE OBD_CAMPAIGN_MAST
            SET CAMP_STATUS = 11, LAUNCH_TIME = next_st
            WHERE CAMP_ID = i_campid;
        END IF;
    END IF;
EXCEPTION WHEN OTHERS THEN
END;
$procedure$
;

