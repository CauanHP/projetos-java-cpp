package com.advanced.queue;

/**
 * Demonstration of message queue
 */
public class QueueDemo {
    public static void main(String[] args) throws Exception {
        MessageQueue queue = new MessageQueue();
        
        // Subscribe to topic
        queue.subscribe("notifications", message -> {
            System.out.println("Consumed: " + message.getPayload());
        });
        
        // Publish messages
        for (int i = 0; i < 10; i++) {
            queue.publish("notifications", "Event #" + i);
        }
        
        Thread.sleep(2000);
        
        System.out.println("Queue size: " + queue.getQueueSize("notifications"));
        queue.shutdown();
    }
}



