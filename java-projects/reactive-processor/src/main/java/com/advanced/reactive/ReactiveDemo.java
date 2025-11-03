package com.advanced.reactive;

import java.util.Arrays;
import java.util.List;
import java.util.concurrent.CompletableFuture;

/**
 * Demonstration of reactive stream processing
 */
public class ReactiveDemo {
    public static void main(String[] args) throws Exception {
        StreamProcessor<Integer> processor = new StreamProcessor<>();
        
        List<Integer> numbers = Arrays.asList(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
        
        // Map operation
        System.out.println("=== Map Operation ===");
        CompletableFuture<Integer> mapped = processor.map(5, x -> x * 2);
        System.out.println("Mapped result: " + mapped.get());
        
        // Filter operation
        System.out.println("\n=== Filter Operation ===");
        CompletableFuture<Integer> filtered = processor.filter(7, x -> x > 5);
        System.out.println("Filtered result: " + filtered.get());
        
        // Process operation
        System.out.println("\n=== Process Operation ===");
        CompletableFuture<Integer> processed = processor.process(10, x -> x + 100);
        System.out.println("Processed result: " + processed.get());
        
        // Count operation
        System.out.println("\n=== Count Operation ===");
        CompletableFuture<Long> count = processor.count(numbers);
        System.out.println("Count result: " + count.get());
        
        processor.shutdown();
    }
}



