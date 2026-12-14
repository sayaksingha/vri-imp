-- First drop the trigger if it exists
DROP TRIGGER IF EXISTS tgr_obd_retry_policy ON obd_retry_policy;
DROP FUNCTION IF EXISTS trg_fn_obd_retry_policy();

-- Create the trigger function
CREATE OR REPLACE FUNCTION trg_fn_obd_retry_policy()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE obd_campaign_mast
    SET retry_policy_id = 0
    WHERE retry_policy_id = OLD.retry_policy_id;

    RETURN OLD;
END;
$$ LANGUAGE plpgsql;

-- Create the trigger
CREATE TRIGGER tgr_obd_retry_policy
BEFORE DELETE ON obd_retry_policy
FOR EACH ROW
EXECUTE FUNCTION trg_fn_obd_retry_policy();

