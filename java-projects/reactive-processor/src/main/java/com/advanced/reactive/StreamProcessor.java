package com.advanced.reactive;

import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.function.Function;
import java.util.function.Predicate;

/**
 * Reactive stream processor with map, filter, reduce operations
 */
public class StreamProcessor<T> {
    private final ExecutorService executor;
    
    public StreamProcessor() {
        this.executor = Executors.newFixedThreadPool(4);
    }
    
    public <R> CompletableFuture<R> map(T item, Function<T, R> mapper) {
        return CompletableFuture.supplyAsync(() -> mapper.apply(item), executor);
    }
    
    public CompletableFuture<T> filter(T item, Predicate<T> predicate) {
        return CompletableFuture.supplyAsync(() -> {
            if (predicate.test(item)) {
                return item;
            }
            return null;
        }, executor);
    }
    
    public CompletableFuture<T> process(T item, Function<T, T> processor) {
        return CompletableFuture.supplyAsync(() -> processor.apply(item), executor);
    }
    
    public CompletableFuture<Long> count(Iterable<T> items) {
        AtomicInteger count = new AtomicInteger(0);
        
        for (T item : items) {
            CompletableFuture.supplyAsync(() -> {
                count.incrementAndGet();
                return null;
            }, executor);
        }
        
        return CompletableFuture.supplyAsync(() -> (long) count.get(), executor);
    }
    
    public void shutdown() {
        executor.shutdown();
    }
}



