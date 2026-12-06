#import <Foundation/Foundation.h>

FOUNDATION_EXPORT double FMDBVersionNumber;
FOUNDATION_EXPORT const unsigned char FMDBVersionString[];

#import "FMDatabase.h"
#import "FMResultSet.h"
#import "FMDatabaseAdditions.h"
// FMDatabaseQueue and FMDatabasePool run blocks on dispatch queues: not where there are no Blocks
#if defined(__BLOCKS__)
#import "FMDatabaseQueue.h"
#import "FMDatabasePool.h"
#endif
