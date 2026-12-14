CREATE EXTENSION IF NOT EXISTS pg_cron;

DROP PROCEDURE IF EXISTS call_mis_obd_cumulative_main_proc;

CREATE OR REPLACE PROCEDURE call_mis_obd_cumulative_main_proc()
LANGUAGE plpgsql
AS $$
BEGIN
  BEGIN
    CALL mis_obd_cumulative_main_proc();

    COMMIT;
  EXCEPTION
    WHEN OTHERS THEN
      RAISE NOTICE 'SQL EXCEPTION - TERMINATING EVENT FOR STORED PROCEDURE CALL';
      ROLLBACK;
  END;
END;
$$;

SELECT cron.unschedule(jobid)
FROM cron.job
WHERE jobname = 'MIS_CUMULATIVE_EVENT';

SELECT cron.schedule(
  'MIS_CUMULATIVE_EVENT',
  '*/30 * * * *',
  $$CALL call_mis_obd_cumulative_main_proc();$$
);

