package com.advanced.analytics;

import java.util.Random;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * Demonstration of real-time analytics engine
 */
public class AnalyticsDemo {
    public static void main(String[] args) throws Exception {
        AggregationEngine engine = new AggregationEngine();
        
        // Start reporting every 5 seconds
        engine.startReporting(5000);
        
        // Simulate data ingestion
        ScheduledExecutorService dataIngester = Executors.newScheduledThreadPool(2);
        Random random = new Random();
        
        dataIngester.scheduleAtFixedRate(() -> {
            engine.addMetric("requests_per_second", 
                random.nextGaussian() * 10 + 100);
            engine.addMetric("response_time_ms", 
                random.nextGaussian() * 50 + 200);
        }, 0, 100, TimeUnit.MILLISECONDS);
        
        // Run for 30 seconds
        Thread.sleep(30000);
        
        // Final snapshot
        System.out.println("\n=== Final Snapshots ===");
        AggregationEngine.MetricsSnapshot requests = engine.getSnapshot("requests_per_second");
        AggregationEngine.MetricsSnapshot responseTime = engine.getSnapshot("response_time_ms");
        
        System.out.println("Requests: " + requests);
        System.out.println("Response Time: " + responseTime);
        
        dataIngester.shutdown();
        engine.shutdown();
    }
}



