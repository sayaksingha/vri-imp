CREATE SCHEMA IF NOT EXISTS obdbmpdb AUTHORIZATION obdbmp;

GRANT USAGE, CREATE ON SCHEMA obdbmpdb TO obdbmp;

GRANT ALL PRIVILEGES ON ALL TABLES IN SCHEMA obdbmpdb TO obdbmp;
GRANT ALL PRIVILEGES ON ALL SEQUENCES IN SCHEMA obdbmpdb TO obdbmp;

ALTER DEFAULT PRIVILEGES IN SCHEMA obdbmpdb GRANT ALL ON TABLES TO obdbmp;
ALTER DEFAULT PRIVILEGES IN SCHEMA obdbmpdb GRANT ALL ON SEQUENCES TO obdbmp;

SET search_path TO obdbmpdb;
--SET search_path TO obdbmpdb;

\i 'ObdCreateTables.sql'
\i 'ObdInsertDefault.sql'
\i 'ObdCreateProcedure.sql'
\i 'ObdCreateTrigger.sql'

CREATE TABLE obd_complete_mis_cumulative (
        client_id int8 DEFAULT 0 NOT NULL,
        camp_id int8 DEFAULT 0 NOT NULL,
        gen_time timestamp DEFAULT CURRENT_TIMESTAMP NOT NULL,
        evr_event int4 DEFAULT 0 NOT NULL,
        evr_cause int4 DEFAULT 0 NOT NULL,
        evr_reason int4 DEFAULT 0 NOT NULL,
        tot_duration int8 DEFAULT 0 NULL,
        tot_cnt int8 DEFAULT 0 NULL,
        CONSTRAINT obd_complete_mis_cumulative_pkey PRIMARY KEY (client_id, camp_id, gen_time, evr_event, evr_cause, evr_reason)
);

CREATE TABLE procedure_exc_time (
        proc_name varchar(50) NULL,
        from_date timestamp NULL
);


\i 'ObdGuiInsertDefault.sql'
\i 'ObdGuiCreateProc.sql'
--\i 'ObdGuiCreateEvent.sql'

