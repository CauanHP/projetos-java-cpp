package com.advanced.reactive;

import java.util.concurrent.Flow;

/**
 * Publisher implementation for reactive streams
 */
public class Publisher<T> implements Flow.Publisher<T> {
    private final Flow.Subscriber<? super T> subscriber;
    
    public Publisher(Flow.Subscriber<? super T> subscriber) {
        this.subscriber = subscriber;
    }
    
    @Override
    public void subscribe(Flow.Subscriber<? super T> subscriber) {
        subscriber.onSubscribe(new SubscriptionImpl<>(subscriber));
    }
    
    private static class SubscriptionImpl<T> implements Flow.Subscription {
        private final Flow.Subscriber<? super T> subscriber;
        private volatile boolean cancelled;
        
        public SubscriptionImpl(Flow.Subscriber<? super T> subscriber) {
            this.subscriber = subscriber;
        }
        
        @Override
        public void request(long n) {
            if (!cancelled && n > 0) {
                // Simulate demand
            }
        }
        
        @Override
        public void cancel() {
            cancelled = true;
        }
    }
}



