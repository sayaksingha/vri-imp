\c <BMP_dbname>

CREATE USER <OBD_Username> WITH PASSWORD '<OBD_Password>';

-- Create schema and assign ownership to user
CREATE SCHEMA IF NOT EXISTS <OBD_schemaname> AUTHORIZATION <OBD_username>;

-- Grant permissions
GRANT USAGE, CREATE ON SCHEMA <OBD_schemaname> TO <OBD_username>;

-- Optional: Grant ownership of default-created tables/sequences
ALTER DEFAULT PRIVILEGES IN SCHEMA <OBD_schemaname> GRANT ALL ON TABLES TO <OBD_username>;
ALTER DEFAULT PRIVILEGES IN SCHEMA <OBD_schemaname> GRANT ALL ON SEQUENCES TO <OBD_username>;

-- Set search path
SET search_path TO <OBD_schemaname>;

\i 'OBD_BMPCreateTables.sql'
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



