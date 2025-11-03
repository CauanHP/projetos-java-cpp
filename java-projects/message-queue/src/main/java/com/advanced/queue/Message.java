package com.advanced.queue;

import java.io.Serializable;
import java.util.UUID;

/**
 * Message structure for queue
 */
public class Message implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private final String id;
    private final String topic;
    private final Object payload;
    private final long timestamp;
    
    public Message(String topic, Object payload) {
        this.id = UUID.randomUUID().toString();
        this.topic = topic;
        this.payload = payload;
        this.timestamp = System.currentTimeMillis();
    }
    
    public String getId() {
        return id;
    }
    
    public String getTopic() {
        return topic;
    }
    
    public Object getPayload() {
        return payload;
    }
    
    public long getTimestamp() {
        return timestamp;
    }
    
    @Override
    public String toString() {
        return "Message{" +
                "id='" + id + '\'' +
                ", topic='" + topic + '\'' +
                ", payload=" + payload +
                '}';
    }
}



