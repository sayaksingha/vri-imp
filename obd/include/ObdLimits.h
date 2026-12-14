// @(#) $Id: ObdLimits.h,v 1.1.4.3 2016/04/12 21:59:51 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdLimits.h
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION
//
// Originated : Roopa A M                                   23-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_LIMITS_DEF_H
#define INCL_OBD_LIMITS_DEF_H

#define MIN_SEM_KEY                    1000
#define MAX_SEM_KEY                    9999

#define MIN_SHM_KEY                    1000
#define MAX_SHM_KEY                    9999

#define MIN_MSG_Q_KEY                  1000
#define MAX_MSG_Q_KEY                  9999
#define TTS_MAX_LEN                    1024
#define MIN_BOOL                       0
#define MAX_BOOL                       1

//#define IVR_MAX_DB_NAME_LEN                25
#define MAX_DB_USER_NAME               25
#define MAX_DB_PASSWD_LEN              25

#define MAX_MSISDN_LEN                 21
#define MIN_MSISDN_LEN                 1

#define OBD_MIN_IPC_KEY                1000
#define OBD_MAX_IPC_KEY                9999

#define OBD_MIN_MSG_Q_KEY              1000
#define OBD_MAX_MSG_Q_KEY              9999

#define OBD_MIN_IN_RETRY_ATTEMPTS      1
#define OBD_MAX_IN_RETRY_ATTEMPTS      10

#define OBD_MIN_COUNTRY_CODE_LEN       1
#define OBD_MAX_COUNTRY_CODE_LEN       5

#define OBD_MIN_RESERVE_POOL_PERCENT   0
#define OBD_MAX_RESERVE_POOL_PERCENT   100

#define OBD_MIN_SHARED_POOL_OVERLOAD   1
#define OBD_MAX_SHARED_POOL_OVERLOAD   1000

#define OBD_MIN_RESERVE_POOL_OVERLOAD   0
#define OBD_MAX_RESERVE_POOL_OVERLOAD   1
#define OBD_MIN_CHANNEL_RESET_INTERVAL  1
#define OBD_MAX_CHANNEL_RESET_INTERVAL  86400 
#define OBD_MIN_PATH_LEN                1
#define OBD_MAX_PATH_LEN                300
#define OBD_MAX_TTS_LEN                 2048
#define OBD_MIN_DTMF_TIMEOUT            2
#define OBD_MAX_DTMF_TIMEOUT            30
#endif
