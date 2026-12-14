--  @(#) $Id: RESCHEDULE_CAMP.sql,v 1.1.4.3 2016/04/12 21:59:50 shijuc Exp $
DELIMITER //
DROP PROCEDURE IF EXISTS RESCHEDULE_CAMP;
//
DROP PROCEDURE IF EXISTS ivr.RESCHEDULE_CAMP;
CREATE PROCEDURE ivr.`RESCHEDULE_CAMP`(IN i_campid int,
      IN i_clientid int,
      IN i_dispatcher_exit int)
RescheduleCampProce:                                       
BEGIN
DECLARE TotalCount int DEFAULT 0;
DECLARE sec_left   INT DEFAULT 0;
DECLARE att_count  INT DEFAULT 0;
DECLARE scount     INT DEFAULT 0;
DECLARE fcount     INT DEFAULT 0;
DECLARE lcount     INT DEFAULT 0;
DECLARE dcount     INT DEFAULT 0;
DECLARE firstcount INT DEFAULT 0;
DECLARE camp_st    INT DEFAULT 0;
DECLARE rcount     INT DEFAULT 0;
DECLARE listid     INT DEFAULT 0;
DECLARE next_st    DATETIME DEFAULT NULL;
DECLARE update_flg INT DEFAULT 0;
DECLARE dispactive SMALLINT DEFAULT 1;

DECLARE query VARCHAR(500) DEFAULT NULL;
DECLARE sec varchar(30) DEFAULT 0;
DECLARE seq int DEFAULT 0;

select TIME_FORMAT(sysdate(),'%H%i%S') INTO sec;
SET @indx = sec;


SELECT LIST_ID, SUCCESS_COUNT, FAILURE_COUNT, LIST_REC_COUNT, DIALLED_COUNT, FIRST_ATTEMPT_COUNT, CALLS_IN_PROGRESS, DISP_ACTIVE, CAMP_STATUS
INTO listid, scount, fcount, lcount, dcount, firstcount, rcount, dispactive, camp_st
FROM OBD_CAMPAIGN_MAST
WHERE CLIENT_ID = i_clientid AND CAMP_ID = i_campid;

IF (i_dispatcher_exit = 1)
   THEN
IF ((rcount != 0) OR (camp_st != 2))
   THEN
   LEAVE RescheduleCampProce;
   END IF;
   END IF;

   SET TotalCount = scount + fcount;

   IF TotalCount = lcount
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = 5
   WHERE CAMP_ID = i_campid;

   UPDATE OBD_DL_MAST
   SET DL_STATUS = 0
   WHERE CLIENT_ID = i_clientid
   AND DL_ID = listid;

   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS - 1
   WHERE CLIENT_ID = i_clientid;

   ELSE

   SET att_count = lcount - firstcount;       

   IF rcount = 0 AND camp_st != 2
   THEN
   SET update_flg = 1;
   UPDATE OBD_DL_MAST
   SET DL_STATUS = 0
   WHERE CLIENT_ID = i_clientid
   AND DL_ID = listid;

   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS - 1
   WHERE CLIENT_ID = i_clientid;

SELECT MIN(START_TIME)
   INTO next_st
   FROM OBD_SCHEDULE
   WHERE CAMP_ID = i_campid
AND START_TIME >= SYSDATE()
   AND SCHEDULE_STATUS = 0;
   END IF;

   IF (att_count = 0 OR (dispactive = 0 AND camp_st = 2)) AND rcount = 0
   THEN
   IF update_flg = 0
   THEN
   UPDATE OBD_DL_MAST
   SET DL_STATUS = 0
   WHERE CLIENT_ID = i_clientid
   AND DL_ID = listid;

   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS - 1
   WHERE CLIENT_ID = i_clientid;
   END IF;

SELECT MIN(START_TIME)
   INTO next_st
   FROM OBD_SCHEDULE
   WHERE CAMP_ID = i_campid
AND START_TIME >= SYSDATE()
   AND SCHEDULE_STATUS = 0;

   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = 11, LAUNCH_TIME = next_st
   WHERE CAMP_ID = i_campid;
   END IF;
   END IF;
   END RescheduleCampProce;
   //
