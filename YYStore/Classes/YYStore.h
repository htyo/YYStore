//
//  YYStore.h
//  Pods-YYStore_Example
//
//  Created by 云庭 on 2025/9/22.
//

#import <Foundation/Foundation.h>
#import <StoreKit/StoreKit.h>

NS_ASSUME_NONNULL_BEGIN

@protocol YYStoreContentDownloader;
@protocol YYStoreReceiptVerificator;
@protocol YYStoreTransactionPersistor;
@protocol YYStoreObserver;

extern NSString *const YYStoreErrorDomain;
extern NSInteger const YYStoreErrorCodeDownloadCanceled;
extern NSInteger const YYStoreErrorCodeUnknownProductIdentifier;
extern NSInteger const YYStoreErrorCodeUnableToCompleteVerification;

@interface YYStore : NSObject<SKPaymentTransactionObserver>

+ (YYStore*)defaultStore;

#pragma mark StoreKit Wrapper

+ (BOOL)canMakePayments;

- (void)addPayment:(NSString*)productIdentifier;

- (void)addPayment:(NSString*)productIdentifier
           success:(nullable void (^)(SKPaymentTransaction *transaction))successBlock
           failure:(nullable void (^)(SKPaymentTransaction *transaction, NSError *error))failureBlock;

- (void)addPayment:(NSString*)productIdentifier
              user:(nullable NSString*)userIdentifier
           success:(nullable void (^)(SKPaymentTransaction *transaction))successBlock
           failure:(nullable void (^)(SKPaymentTransaction *transaction, NSError *error))failureBlock __attribute__((availability(ios,introduced=7.0)));



- (void)addPayment:(NSString*)productIdentifier discount:(nullable SKPaymentDiscount *) discount API_AVAILABLE(ios(12.2));

- (void)addPayment:(NSString*)productIdentifier
          discount:(nullable SKPaymentDiscount *) discount
           success:(nullable void (^)(SKPaymentTransaction *transaction))successBlock
           failure:(nullable void (^)(SKPaymentTransaction *transaction, NSError *error))failureBlock API_AVAILABLE(ios(12.2));

- (void)addPayment:(NSString*)productIdentifier
              user:(nullable NSString*)userIdentifier
          discount:(nullable SKPaymentDiscount *) discount
           success:(nullable void (^)(SKPaymentTransaction *transaction))successBlock
           failure:(nullable void (^)(SKPaymentTransaction *transaction, NSError *error))failureBlock API_AVAILABLE(ios(12.2));

- (void)requestProducts:(NSSet*)identifiers;

- (void)requestProducts:(NSSet*)identifiers
                success:(nullable void (^)(NSArray *products, NSArray *invalidProductIdentifiers))successBlock
                failure:(nullable void (^)(NSError *error))failureBlock;

- (void)restoreTransactions;

- (void)restoreTransactionsOnSuccess:(nullable void (^)(NSArray *transactions))successBlock
                             failure:(nullable void (^)(NSError *error))failureBlock;

- (void)restoreTransactionsOfUser:(NSString*)userIdentifier
                        onSuccess:(nullable void (^)(NSArray *transactions))successBlock
                          failure:(nullable void (^)(NSError *error))failureBlock __attribute__((availability(ios,introduced=7.0)));

#pragma mark Receipt

+ (NSURL*)receiptURL __attribute__((availability(ios,introduced=7.0)));


- (void)refreshReceipt __attribute__((availability(ios,introduced=7.0)));

- (void)refreshReceiptOnSuccess:(nullable void (^)(void))successBlock
                        failure:(nullable void (^)(NSError *error))failureBlock __attribute__((availability(ios,introduced=7.0)));

@property (nonatomic, weak) id<YYStoreContentDownloader> contentDownloader;

@property (nonatomic, weak) id<YYStoreReceiptVerificator> receiptVerificator;

@property (nonatomic, weak) id<YYStoreTransactionPersistor> transactionPersistor;


#pragma mark Product management

- (SKProduct*)productForIdentifier:(NSString*)productIdentifier;

+ (NSString*)localizedPriceOfProduct:(SKProduct*)product;

#pragma mark Notifications

- (void)addStoreObserver:(id<YYStoreObserver>)observer;

- (void)removeStoreObserver:(id<YYStoreObserver>)observer;

@end

@protocol YYStoreContentDownloader <NSObject>

- (void)downloadContentForTransaction:(SKPaymentTransaction*)transaction
                              success:(void (^)(void))successBlock
                             progress:(void (^)(float progress))progressBlock
                              failure:(void (^)(NSError *error))failureBlock;

@end

@protocol YYStoreTransactionPersistor<NSObject>

- (void)persistTransaction:(SKPaymentTransaction*)transaction;

@end

@protocol YYStoreReceiptVerificator <NSObject>

- (void)verifyTransaction:(SKPaymentTransaction*)transaction
                  success:(void (^)(void))successBlock
                  failure:(void (^)(NSError *error))failureBlock;

@end

@protocol YYStoreObserver<NSObject>
@optional

- (void)storeDownloadCanceled:(NSNotification*)notification __attribute__((availability(ios,introduced=6.0)));

- (void)storeDownloadFailed:(NSNotification*)notification __attribute__((availability(ios,introduced=6.0)));

- (void)storeDownloadFinished:(NSNotification*)notification __attribute__((availability(ios,introduced=6.0)));

- (void)storeDownloadPaused:(NSNotification*)notification __attribute__((availability(ios,introduced=6.0)));

- (void)storeDownloadUpdated:(NSNotification*)notification __attribute__((availability(ios,introduced=6.0)));

- (void)storePaymentTransactionDeferred:(NSNotification*)notification __attribute__((availability(ios,introduced=8.0)));

- (void)storePaymentTransactionFailed:(NSNotification*)notification;

- (void)storePaymentTransactionFinished:(NSNotification*)notification;

- (void)storeProductsRequestFailed:(NSNotification*)notification;

- (void)storeProductsRequestFinished:(NSNotification*)notification;

- (void)storeRefreshReceiptFailed:(NSNotification*)notification __attribute__((availability(ios,introduced=7.0)));

- (void)storeRefreshReceiptFinished:(NSNotification*)notification __attribute__((availability(ios,introduced=7.0)));

- (void)storeRestoreTransactionsFailed:(NSNotification*)notification;

- (void)storeRestoreTransactionsFinished:(NSNotification*)notification;

@end

@interface NSNotification(YYStore)

@property (nonatomic, readonly) float rm_downloadProgress;


@property (nonatomic, readonly) NSArray *rm_invalidProductIdentifiers;

@property (nonatomic, readonly) NSString *rm_productIdentifier;

@property (nonatomic, readonly) NSArray *rm_products;

@property (nonatomic, readonly) SKDownload *rm_storeDownload __attribute__((availability(ios,introduced=6.0)));

@property (nonatomic, readonly) NSError *rm_storeError;

@property (nonatomic, readonly) SKPaymentTransaction *rm_transaction;

@property (nonatomic, readonly) NSArray *rm_transactions;

@end

NS_ASSUME_NONNULL_END
