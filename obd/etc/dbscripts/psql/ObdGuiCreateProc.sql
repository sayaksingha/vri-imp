-- DROP PROCEDURE mis_obd_comp_cumulative_proc(in text, in timestamp, in timestamp, out int2);

CREATE OR REPLACE PROCEDURE mis_obd_comp_cumulative_proc(IN mis_table text, IN proc_exetime timestamp without time zone, IN end_time timestamp without time zone, OUT exception_key smallint)
 LANGUAGE plpgsql
AS $procedure$
DECLARE
    lgen_date TIMESTAMP;
    lclient_id INTEGER;
    lcamp_id INTEGER;
    levr_event SMALLINT;
    levr_cause SMALLINT;
    levr_reason SMALLINT;
    ltot_dur_cnt INTEGER := 0;
    ltot_cnt INTEGER := 0;
    no_more_rows BOOLEAN := FALSE;
    ext_from_proc BOOLEAN := FALSE;

    rec RECORD;
    cnt_sql TEXT;
    insert_query TEXT;
    sqlquery TEXT;
    sqlquery1 TEXT;
BEGIN
    exception_key := 0;

    -- Check if relevant data exists
    BEGIN
        cnt_sql := FORMAT(
            'SELECT evr_event FROM %I WHERE gen_time >= $1 AND gen_time < $2 
             AND ((evr_event IN (51, 53, 54) AND evr_cause IN (51, 52)) 
             OR evr_reason IN (206, 212, 244, 245, 243, 249, 247, 248, 241, 242, 221, 222, 223, 251)) LIMIT 1',
            mis_table
        );
        EXECUTE cnt_sql USING proc_exetime, end_time;
    EXCEPTION
        WHEN OTHERS THEN
            exception_key := 1;
            RAISE NOTICE 'SQL EXCEPTION - TERMINATING THE PROCEDURE, TABLE NOT FOUND OR INVALID - %', mis_table;
            RETURN;
    END;

    -- Proceed if no exception so far
    IF exception_key = 0 THEN
        -- Create temporary table
        BEGIN
            EXECUTE 'DROP TABLE IF EXISTS mis_temp_table';
            EXECUTE '
                CREATE TEMP TABLE mis_temp_table (
                    client_id INTEGER,
                    camp_id INTEGER,
                    gen_time TIMESTAMP,
                    evr_event SMALLINT,
                    evr_cause SMALLINT,
                    evr_reason SMALLINT,
                    tot_duration INTEGER,
                    tot_cnt INTEGER
                ) ON COMMIT DROP';

            insert_query := FORMAT(
                'INSERT INTO mis_temp_table(gen_time, client_id, camp_id, evr_event, evr_cause, evr_reason, tot_duration, tot_cnt)
                 SELECT DATE_TRUNC(''hour'', gen_time),
                        (SELECT client_id FROM obd_campaign_mast WHERE obd_campaign_mast.camp_id = %I.camp_id),
                        camp_id, evr_event, evr_cause, evr_reason,
                        SUM(duration), COUNT(*)
                 FROM %I
                 WHERE gen_time >= $1 AND gen_time < $2
                 AND ((evr_event IN (51, 53, 54) AND evr_cause IN (51, 52))
                 OR evr_reason IN (206, 212, 244, 245, 243, 249, 247, 248, 241, 242, 221, 222, 223, 251))
                 GROUP BY DATE_TRUNC(''hour'', gen_time), camp_id, evr_event, evr_cause, evr_reason',
                 mis_table, mis_table);

            EXECUTE insert_query USING proc_exetime, end_time;

        EXCEPTION
            WHEN OTHERS THEN
                exception_key := 1;
                RAISE NOTICE 'SQL EXCEPTION - TEMP TABLE ERROR - %', mis_table;
                RETURN;
        END;

        -- Loop through temporary table
        FOR rec IN SELECT * FROM mis_temp_table LOOP
            BEGIN
                -- Attempt to insert
                sqlquery := '
                    INSERT INTO obd_complete_mis_cumulative
                        (gen_time, client_id, camp_id, evr_event, evr_cause, evr_reason, tot_duration, tot_cnt)
                    VALUES
                        ($1, $2, $3, $4, $5, $6, $7, $8)';
                EXECUTE sqlquery USING
                    rec.gen_time, rec.client_id, rec.camp_id,
                    rec.evr_event, rec.evr_cause, rec.evr_reason,
                    rec.tot_duration, rec.tot_cnt;

            EXCEPTION
                WHEN unique_violation THEN
                    -- On duplicate, do update
                    sqlquery1 := '
                        UPDATE obd_complete_mis_cumulative
                        SET tot_cnt = tot_cnt + $1,
                            tot_duration = tot_duration + $2
                        WHERE gen_time = $3
                          AND evr_event = $4
                          AND evr_cause = $5
                          AND evr_reason = $6';
                    EXECUTE sqlquery1 USING
                        rec.tot_cnt, rec.tot_duration, rec.gen_time,
                        rec.evr_event, rec.evr_cause, rec.evr_reason;
                WHEN OTHERS THEN
                    exception_key := 1;
                    RAISE NOTICE 'ERROR OCCURRED - TERMINATING PROCEDURE ON INSERT/UPDATE';
                    RETURN;
            END;
        END LOOP;
    END IF;
END;
$procedure$
;


CREATE OR REPLACE PROCEDURE mis_obd_cumulative_main_proc()
LANGUAGE plpgsql
AS $$
DECLARE
    mis_table TEXT;
    mis_table_lower TEXT;
    day_index SMALLINT := 0;
    start_time TIMESTAMP;
    proc_exetime TIMESTAMP;
    EXCEPTION_KEY SMALLINT := 0;
    table_exists BOOLEAN;
BEGIN
    -- Set start_time to current timestamp minus 1 minute
    SELECT (CURRENT_TIMESTAMP - INTERVAL '1 minute') INTO start_time;

    -- Get last execution time
    SELECT from_date INTO proc_exetime
    FROM procedure_exc_time
    WHERE proc_name = 'MIS_OBD_COMPLETE_CUMULATIVE_PROC';

    -- Loop through dates
    LOOP
        EXIT WHEN (proc_exetime + (day_index || ' days')::INTERVAL) > start_time;

        mis_table := 'ivr_evr_details_' || TO_CHAR(proc_exetime + (day_index || ' days')::INTERVAL, 'DDMM');
        mis_table_lower := LOWER(mis_table);

        -- Check if table exists in the current connected schema
        SELECT EXISTS (
            SELECT 1
            FROM information_schema.tables
            WHERE table_schema = current_schema()
              AND table_name = mis_table_lower
        ) INTO table_exists;

        IF table_exists THEN
            -- Call the subprocedure without schema prefix
            CALL mis_obd_comp_cumulative_proc(mis_table_lower, proc_exetime, start_time, EXCEPTION_KEY);

            IF EXCEPTION_KEY = 1 THEN
                RAISE NOTICE 'ERROR IN SUB PROCEDURE, EXITING LOOP';
                EXIT;
            END IF;
        ELSE
            RAISE NOTICE 'SKIPPING - TABLE NOT FOUND: %', mis_table_lower;
        END IF;

        day_index := day_index + 1;
    END LOOP;

    -- Update execution time if successful
    IF EXCEPTION_KEY = 0 THEN
        UPDATE procedure_exc_time
        SET from_date = start_time
        WHERE proc_name = 'MIS_OBD_COMPLETE_CUMULATIVE_PROC';
    END IF;

EXCEPTION
    WHEN OTHERS THEN
        RAISE NOTICE 'SQL EXCEPTION - TERMINATING THE MAIN PROCEDURE';
END;
$$;



