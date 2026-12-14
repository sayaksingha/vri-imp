DO $$
BEGIN
   IF EXISTS (SELECT FROM pg_roles WHERE rolname = 'obdbmp') THEN
      DROP OWNED BY obdbmp CASCADE;
      DROP ROLE obdbmp;
   END IF;
END
$$;

DROP DATABASE IF EXISTS obdbmpdb;
CREATE DATABASE obdbmpdb OWNER postgres;

CREATE USER obdbmp WITH PASSWORD 'obdbmp';

ALTER DATABASE obdbmpdb OWNER TO obdbmp;
