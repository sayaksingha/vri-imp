// @(#) $Id: BmpSmppMsgInfoHashTable.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// HashTableDemo.h
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2006
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : 
//----------------------------------------------------------------------
#ifndef INCL_BMP_SMPP_MSG_INFO_HASH_TABLE_H
#define INCL_BMP_SMPP_MSG_INFO_HASH_TABLE_H

#include "HashTable.h"
#include "BmpConstsDef.h"
#include "BmpStructs.h"

#define MAX_KEY_SIZE          65

struct  MapDetail
{
   TEXT   msgRefNum[MAX_KEY_SIZE];
};

typedef HashTable<TEXT, MAX_KEY_SIZE, SmppMsgInfo> SmppMsgHashTable;
//typedef HashTable<TEXT, MAX_KEY_SIZE, TEXT> SmppMappingHash;
typedef HashTable<TEXT, MAX_KEY_SIZE, MapDetail> SmppMappingHash;

class BmpSmppMsgInfoHash
{
   public:
      BmpSmppMsgInfoHash();

      ~BmpSmppMsgInfoHash();

      BOOLEAN Init(UINT32 lSize);

      BOOLEAN InitHashTable();

      BOOLEAN InitMapHashTable();

      BOOLEAN ResetShm();

      HashTableError InsertIntoHash(TEXT * key, SmppMsgInfo& lSmppMsgInfo);

      HashTableError GetFromHash(TEXT * key, SmppMsgInfo& lSmppMsgInfo);

      HashTableError DeleteFromHash(TEXT * key, SmppMsgInfo& lSmppMsgInfo);

      void HashTableInformation(UINT32 &lCount, UINT16 &lUsage);

      HashTableError InsertMapDetail(TEXT * key, TEXT* value);

      HashTableError GetMsgRefNum(TEXT * key, TEXT* value);

      HashTableError DeleteMapDetail(TEXT * key, TEXT* value);


   protected:
      BOOLEAN              ReadConfig();

      INT32                mShmId;
      UINT32               mShmKey;
      UINT32               mSemKey;

      SmppMsgHashTable     mHashRefDir;

      TEXT *               mpHashTableMemory;             

      UINT32               mShmCmdMapKey;
      UINT32               mSemCmdMapKey;

      SmppMappingHash      mHashMapDir;
      TEXT *               mpHashMapMemory;

      UINT32               mHashTableSize;
      UINT32               mHashMapTabSize;

      MapDetail            mMapDetail;
};

#endif
