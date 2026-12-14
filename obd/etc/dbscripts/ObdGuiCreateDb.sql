CREATE TABLE `OBD_COMPLETE_MIS_CUMULATIVE` (
  `CLIENT_ID` int(11) NOT NULL default '0',
  `CAMP_ID` int(11) NOT NULL default '0',
  `GEN_TIME` datetime NOT NULL default '0000-00-00 00:00:00',
  `EVR_EVENT` smallint(6) NOT NULL default '0',
  `EVR_CAUSE` smallint(6) NOT NULL default '0',
  `EVR_REASON` smallint(6) NOT NULL default '0',
  `TOT_DURATION` int(11) default '0',
  `TOT_CNT` int(11) default '0',
  PRIMARY KEY  (`CLIENT_ID`,`CAMP_ID`,`GEN_TIME`,`EVR_EVENT`,`EVR_CAUSE`,`EVR_REASON`)
) ENGINE=InnoDB DEFAULT CHARSET=latin1;

CREATE TABLE `PROCEDURE_EXC_TIME` (
  `PROC_NAME` varchar(50) default NULL,
  `FROM_DATE` datetime default NULL
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

COMMIT;

source ObdGuiInsertDefault.sql
source ObdGuiCreateProc.sql
source ObdGuiCreateEvent.sql
